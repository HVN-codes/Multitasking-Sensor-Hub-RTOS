#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

#define LED_PIN 2

// TASK 1: Sensor Reading - Priority 2
void sensorTask(void *parameter) {
  unsigned long previousTime = 0;
  TickType_t lastWakeTime = xTaskGetTickCount();

  while (1) {
    unsigned long currentTime = millis();

    if (previousTime != 0) {
      Serial.print("Sensor Task Period: ");
      Serial.print(currentTime - previousTime);
      Serial.println(" ms");
    }
    previousTime = currentTime;

    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    Serial.print("Acceleration X: ");
    Serial.println(a.acceleration.x);

    vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(1000));
  }
}

// TASK 2: LED Heartbeat - Priority 1
void ledTask(void *parameter) {
  unsigned long previousTime = 0;
  bool ledState = false;
  TickType_t lastWakeTime = xTaskGetTickCount();

  while (1) {
    unsigned long currentTime = millis();

    if (previousTime != 0) {
      Serial.print("LED Task Period: ");
      Serial.print(currentTime - previousTime);
      Serial.println(" ms");
    }
    previousTime = currentTime;

    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);

    vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(500));
  }
}

// TASK 3: Serial Reporting - Priority 1
void serialTask(void *parameter) {
  unsigned long previousTime = 0;
  TickType_t lastWakeTime = xTaskGetTickCount();

  while (1) {
    unsigned long currentTime = millis();

    if (previousTime != 0) {
      Serial.print("Serial Task Period: ");
      Serial.print(currentTime - previousTime);
      Serial.println(" ms");
    }
    previousTime = currentTime;

    Serial.println("ESP32 Sensor Hub Running");

    vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(2000));
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Wire.begin(21, 22);

  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1) {
      vTaskDelay(pdMS_TO_TICKS(100));
    }
  }

  Serial.println("MPU6050 initialized!");

  xTaskCreate(sensorTask, "Sensor Task", 4096, NULL, 2, NULL);
  xTaskCreate(ledTask, "LED Task", 2048, NULL, 1, NULL);
  xTaskCreate(serialTask, "Serial Task", 2048, NULL, 1, NULL);
}

void loop() {
  vTaskDelay(pdMS_TO_TICKS(1000));
}

