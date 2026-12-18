#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <LittleFS.h>
#include <esp_task_wdt.h>
#include <esp_idf_version.h>
#include <esp_system.h>

// =====================================================
// HARDWARE
// =====================================================
#define LED_PIN 2
#define BUTTON_PIN 4

Adafruit_MPU6050 mpu;

// =====================================================
// WIFI AND MQTT
// =====================================================
const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* topic = "altrion/sensorhub/esp32/test01";

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// =====================================================
// LITTLEFS
// =====================================================
#define LOG_FILE "/sensor_log.txt"
#define OLD_LOG_FILE "/sensor_old.txt"
#define MAX_FILE_SIZE 2048

// =====================================================
// SENSOR DATA
// =====================================================
struct SensorData {
  unsigned long timestamp;
  float accelerationX;
};

// =====================================================
// FREERTOS OBJECTS
// =====================================================
#define QUEUE_SIZE 50

QueueHandle_t logQueue;
QueueHandle_t mqttQueue;
SemaphoreHandle_t buttonSemaphore;

TaskHandle_t sensorTaskHandle = NULL;
TaskHandle_t loggingTaskHandle = NULL;
TaskHandle_t mqttTaskHandle = NULL;
TaskHandle_t ledTaskHandle = NULL;
TaskHandle_t buttonTaskHandle = NULL;
TaskHandle_t watchdogTaskHandle = NULL;

// =====================================================
// WATCHDOG CONFIGURATION
// =====================================================
#define WDT_TIMEOUT_MS 8000

volatile uint32_t sensorHeartbeat = 0;
volatile uint32_t ledHeartbeat = 0;

volatile bool simulateHang = false;
bool watchdogReady = false;

// =====================================================
// SOAK TEST METRICS
// =====================================================
#define SOAK_TEST_DURATION 3600000UL

unsigned long soakStartTime = 0;
unsigned long lastStackReport = 0;

uint32_t droppedLogReadings = 0;
uint32_t droppedMqttReadings = 0;

uint32_t wifiConnections = 0;
uint32_t mqttConnections = 0;

bool soakReportPrinted = false;

// =====================================================
// BUTTON ISR
// =====================================================
void IRAM_ATTR buttonISR() {
  BaseType_t higherPriorityTaskWoken = pdFALSE;

  xSemaphoreGiveFromISR(
    buttonSemaphore,
    &higherPriorityTaskWoken
  );

  if (higherPriorityTaskWoken == pdTRUE) {
    portYIELD_FROM_ISR();
  }
}

// =====================================================
// QUEUE HELPER
// =====================================================
void enqueueLatest(QueueHandle_t queue, SensorData data) {

  if (xQueueSend(queue, &data, 0) != pdPASS) {

    SensorData discarded;

    if (xQueueReceive(queue, &discarded, 0) == pdPASS) {

      if (queue == logQueue) {
        droppedLogReadings++;
      }

      if (queue == mqttQueue) {
        droppedMqttReadings++;
      }

      xQueueSend(queue, &data, 0);
    }
  }
}

// =====================================================
// LOG ROTATION
// =====================================================
void rotateLogFile() {

  if (!LittleFS.exists(LOG_FILE)) return;

  File file = LittleFS.open(LOG_FILE, "r");

  if (!file) return;

  size_t fileSize = file.size();
  file.close();

  if (fileSize >= MAX_FILE_SIZE) {

    if (LittleFS.exists(OLD_LOG_FILE)) {
      LittleFS.remove(OLD_LOG_FILE);
    }

    if (LittleFS.rename(LOG_FILE, OLD_LOG_FILE)) {
      Serial.println("Log file rotated!");
    } else {
      Serial.println("Log rotation failed!");
    }
  }
}

// =====================================================
// WIFI CONNECTION
// =====================================================
bool connectWiFi() {

  if (WiFi.status() == WL_CONNECTED) {
    return true;
  }

  Serial.println("Connecting to WiFi...");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    vTaskDelay(pdMS_TO_TICKS(500));
  }

  wifiConnections++;

  Serial.println("WiFi connected!");

  return true;
}

// =====================================================
// MQTT CONNECTION
// =====================================================
void connectMQTT() {

  while (!mqttClient.connected()) {

    if (WiFi.status() != WL_CONNECTED) {
      connectWiFi();
    }

    Serial.println("Connecting to MQTT...");

    if (mqttClient.connect("ESP32_SensorHub_Week4")) {

      mqttConnections++;

      Serial.println("MQTT connected!");

    } else {

      Serial.print("MQTT connection failed. State: ");
      Serial.println(mqttClient.state());

      vTaskDelay(pdMS_TO_TICKS(2000));
    }
  }
}

// =====================================================
// TASK 1: SENSOR READING
// =====================================================
void sensorTask(void *parameter) {

  TickType_t lastWakeTime = xTaskGetTickCount();

  for (;;) {

    sensors_event_t a, g, temp;

    mpu.getEvent(&a, &g, &temp);

    SensorData data;

    data.timestamp = millis();
    data.accelerationX = a.acceleration.x;

    enqueueLatest(logQueue, data);
    enqueueLatest(mqttQueue, data);

    // Simulate sensor task heartbeat failure.
    if (!simulateHang) {
      sensorHeartbeat++;
    }

    vTaskDelayUntil(
      &lastWakeTime,
      pdMS_TO_TICKS(1000)
    );
  }
}

// =====================================================
// TASK 2: LITTLEFS LOGGING
// =====================================================
void loggingTask(void *parameter) {

  SensorData data;

  for (;;) {

    if (xQueueReceive(
          logQueue,
          &data,
          portMAX_DELAY
        ) == pdPASS) {

      rotateLogFile();

      File file = LittleFS.open(LOG_FILE, "a");

      if (file) {

        file.print("Timestamp: ");
        file.print(data.timestamp);

        file.print(" ms, Acceleration X: ");

        file.println(data.accelerationX, 2);

        file.close();

        Serial.println("Reading saved to LittleFS");

      } else {

        Serial.println("File opening failed!");
      }
    }
  }
}

// =====================================================
// TASK 3: MQTT PUBLISHING
// =====================================================
void mqttTask(void *parameter) {

  SensorData data;

  for (;;) {

    if (WiFi.status() != WL_CONNECTED) {
      connectWiFi();
    }

    if (!mqttClient.connected()) {
      connectMQTT();
    }

    mqttClient.loop();

    if (xQueueReceive(
          mqttQueue,
          &data,
          pdMS_TO_TICKS(200)
        ) == pdPASS) {

      char message[120];

      snprintf(
        message,
        sizeof(message),
        "{\"timestamp\":%lu,\"acceleration_x\":%.2f}",
        data.timestamp,
        data.accelerationX
      );

      if (mqttClient.publish(topic, message)) {

        Serial.print("MQTT Published: ");
        Serial.println(message);

      } else {

        Serial.println("MQTT publish failed!");
      }
    }

    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// =====================================================
// TASK 4: LED HEARTBEAT
// =====================================================
void ledTask(void *parameter) {

  pinMode(LED_PIN, OUTPUT);

  for (;;) {

    digitalWrite(LED_PIN, HIGH);
    ledHeartbeat++;

    vTaskDelay(pdMS_TO_TICKS(500));

    digitalWrite(LED_PIN, LOW);
    ledHeartbeat++;

    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

// =====================================================
// TASK 5: BUTTON EVENT
// =====================================================
void buttonTask(void *parameter) {

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  for (;;) {

    if (xSemaphoreTake(
          buttonSemaphore,
          portMAX_DELAY
        ) == pdTRUE) {

      vTaskDelay(pdMS_TO_TICKS(50));

      if (digitalRead(BUTTON_PIN) == LOW) {
        Serial.println("Button pressed!");
      }
    }
  }
}

// =====================================================
// TASK 6: WATCHDOG MONITOR
// =====================================================
void watchdogTask(void *parameter) {

  esp_err_t result = esp_task_wdt_add(NULL);

  if (result != ESP_OK) {

    Serial.printf(
      "Watchdog registration failed: %d\n",
      result
    );

    vTaskDelete(NULL);
    return;
  }

  Serial.println("Watchdog task registered!");

  uint32_t previousSensorHeartbeat = sensorHeartbeat;
  uint32_t previousLedHeartbeat = ledHeartbeat;

  for (;;) {

    vTaskDelay(pdMS_TO_TICKS(2000));

    uint32_t currentSensorHeartbeat = sensorHeartbeat;
    uint32_t currentLedHeartbeat = ledHeartbeat;

    bool sensorHealthy =
      currentSensorHeartbeat != previousSensorHeartbeat;

    bool ledHealthy =
      currentLedHeartbeat != previousLedHeartbeat;

    previousSensorHeartbeat = currentSensorHeartbeat;
    previousLedHeartbeat = currentLedHeartbeat;

    if (sensorHealthy && ledHealthy) {

      esp_task_wdt_reset();

      Serial.println("Watchdog: System healthy");

    } else {

      Serial.println("WATCHDOG: Task heartbeat missing!");
      Serial.println("Watchdog reset withheld.");
      Serial.println("Recovery initiated...");

      // Stop feeding the watchdog.
      // Allow its configured timeout to expire.
      vTaskDelay(pdMS_TO_TICKS(WDT_TIMEOUT_MS + 1000));

      // Fallback restart if the simulator does not
      // automatically reset after the watchdog timeout.
      Serial.println("Fallback recovery: Restarting ESP32...");

      esp_restart();
    }
  }
}

// =====================================================
// WATCHDOG INITIALIZATION
// =====================================================
void initializeWatchdog() {

  esp_task_wdt_config_t config = {};

  config.timeout_ms = WDT_TIMEOUT_MS;
  config.idle_core_mask = 0;
  config.trigger_panic = true;

  esp_err_t result = esp_task_wdt_init(&config);

  if (result == ESP_ERR_INVALID_STATE) {
    result = esp_task_wdt_reconfigure(&config);
  }

  if (result == ESP_OK) {

    watchdogReady = true;

    Serial.println("Task Watchdog initialized: 8 seconds");

  } else {

    watchdogReady = false;

    Serial.printf(
      "Watchdog initialization failed: %d\n",
      result
    );
  }
}

// =====================================================
// STACK MONITORING
// =====================================================
void printStackUsage(
  const char* taskName,
  TaskHandle_t handle
) {

  if (handle == NULL) return;

  UBaseType_t freeWords =
    uxTaskGetStackHighWaterMark(handle);

  unsigned int freeBytes =
    freeWords * sizeof(StackType_t);

  Serial.printf(
    "%s - Minimum free stack: %u bytes\n",
    taskName,
    freeBytes
  );
}

void printAllStackUsage() {

  Serial.println("\n----- STACK MONITOR -----");

  printStackUsage("Sensor Task", sensorTaskHandle);
  printStackUsage("Logging Task", loggingTaskHandle);
  printStackUsage("MQTT Task", mqttTaskHandle);
  printStackUsage("LED Task", ledTaskHandle);
  printStackUsage("Button Task", buttonTaskHandle);
  printStackUsage("Watchdog Task", watchdogTaskHandle);

  Serial.println("-------------------------");
}

// =====================================================
// SOAK TEST REPORT
// =====================================================
void printSoakTestReport() {

  Serial.println("\n================================");
  Serial.println("       ONE HOUR SOAK REPORT");
  Serial.println("================================");

  Serial.printf(
    "Log queue dropped readings: %u\n",
    droppedLogReadings
  );

  Serial.printf(
    "MQTT queue dropped readings: %u\n",
    droppedMqttReadings
  );

  Serial.printf(
    "WiFi reconnections: %u\n",
    wifiConnections > 0 ? wifiConnections - 1 : 0
  );

  Serial.printf(
    "MQTT reconnections: %u\n",
    mqttConnections > 0 ? mqttConnections - 1 : 0
  );

  Serial.printf(
    "Current free heap: %u bytes\n",
    ESP.getFreeHeap()
  );

  Serial.printf(
    "Minimum free heap: %u bytes\n",
    ESP.getMinFreeHeap()
  );

  printAllStackUsage();

  Serial.println("One hour soak test completed.");
  Serial.println("================================");
}

// =====================================================
// SETUP
// =====================================================
void setup() {

  Serial.begin(115200);
  delay(500);

  Serial.printf(
    "ESP-IDF version: %d.%d.%d\n",
    ESP_IDF_VERSION_MAJOR,
    ESP_IDF_VERSION_MINOR,
    ESP_IDF_VERSION_PATCH
  );

  Wire.begin(21, 22);

  Serial.println("\nWeek 4 Sensor Hub Starting...");

  if (!LittleFS.begin(true, "/littlefs", 10, "vfs")) {

    Serial.println("LittleFS initialization failed!");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("LittleFS initialized!");

  if (!mpu.begin()) {

    Serial.println("MPU6050 not found!");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("MPU6050 initialized!");

  logQueue = xQueueCreate(
    QUEUE_SIZE,
    sizeof(SensorData)
  );

  mqttQueue = xQueueCreate(
    QUEUE_SIZE,
    sizeof(SensorData)
  );

  buttonSemaphore = xSemaphoreCreateBinary();

  if (logQueue == NULL ||
      mqttQueue == NULL ||
      buttonSemaphore == NULL) {

    Serial.println("FreeRTOS object creation failed!");

    while (true) {
      delay(1000);
    }
  }

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  attachInterrupt(
    digitalPinToInterrupt(BUTTON_PIN),
    buttonISR,
    FALLING
  );

  mqttClient.setServer(mqtt_server, mqtt_port);
  mqttClient.setBufferSize(256);

  initializeWatchdog();

  if (!watchdogReady) {

    Serial.println("Watchdog unavailable. Stopping setup.");

    while (true) {
      delay(1000);
    }
  }

  // Create the five application tasks.
  xTaskCreate(
    sensorTask, "SensorTask",
    4096, NULL, 3, &sensorTaskHandle
  );

  xTaskCreate(
    loggingTask, "LoggingTask",
    4096, NULL, 2, &loggingTaskHandle
  );

  xTaskCreate(
    mqttTask, "MQTTTask",
    6144, NULL, 2, &mqttTaskHandle
  );

  xTaskCreate(
    ledTask, "LEDTask",
    2048, NULL, 1, &ledTaskHandle
  );

  xTaskCreate(
    buttonTask, "ButtonTask",
    2048, NULL, 2, &buttonTaskHandle
  );

  // Create the watchdog supervisor task.
  xTaskCreate(
    watchdogTask, "WatchdogTask",
    3072, NULL, 4, &watchdogTaskHandle
  );

  Serial.println("All six FreeRTOS tasks created!");

  soakStartTime = millis();
  lastStackReport = millis();
}

// =====================================================
// LOOP
// =====================================================
void loop() {

  // Type H in Serial Monitor to simulate sensor failure.
  if (Serial.available()) {

    char command = Serial.read();

    if (command == 'H' || command == 'h') {

      simulateHang = true;

      Serial.println("SIMULATED HANG ACTIVATED!");
    }
  }

  // Print stack usage every 60 seconds.
  if (millis() - lastStackReport >= 60000UL) {

    lastStackReport = millis();

    printAllStackUsage();
  }

  // Print the soak report after one hour.
  if (!soakReportPrinted &&
      millis() - soakStartTime >= SOAK_TEST_DURATION) {

    soakReportPrinted = true;

    printSoakTestReport();
  }

  vTaskDelay(pdMS_TO_TICKS(100));
}
