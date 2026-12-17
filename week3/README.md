Week 3 – Storage and Connectivity

Multitasking Sensor Hub with FreeRTOS (ESP32)

1. Project Overview

This project extends the Week 2 Multitasking Sensor Hub by implementing persistent data logging using LittleFS and wireless communication using MQTT.

The ESP32 collects sensor readings from an MPU6050, stores the readings in flash memory, and publishes sensor data to an MQTT broker. FreeRTOS enables multiple tasks to execute concurrently.

2. Hardware Components

- ESP32 Development Board
- MPU6050 Accelerometer and Gyroscope
- Push Button
- LED
- 220Ω Resistor
- Wokwi Simulator

3. Circuit Connections

Component| ESP32 Connection
MPU6050 SDA| GPIO 21
MPU6050 SCL| GPIO 22
MPU6050 VCC| 3.3V
MPU6050 GND| GND
Push Button| GPIO 4
LED| GPIO 2 through 220Ω resistor

4. FreeRTOS Task Architecture

The firmware implements five concurrent tasks.

Task| Priority| Function
sensorTask| 3| Reads MPU6050 sensor data every second
loggingTask| 2| Stores sensor readings in LittleFS
mqttTask| 2| Manages Wi-Fi, MQTT connection and publishing
buttonTask| 2| Processes button events using a semaphore
ledTask| 1| Controls LED heartbeat

5. LittleFS Flash Storage

LittleFS is used to store sensor readings in ESP32 flash memory.

Implemented features:

- Stores sensor readings with timestamps.
- Writes data to a log file.
- Uses a file-size threshold of 2048 bytes.
- Rotates the log file when the size limit is reached.
- Uses the "vfs" partition available in the Wokwi ESP32 partition table.

6. MQTT Communication

The ESP32 publishes sensor readings to a public MQTT broker.

MQTT configuration:

Parameter| Configuration
Broker| broker.hivemq.com
Port| 1883
Protocol| MQTT over TCP
Topic| altrion/sensorhub/esp32/test01
Wi-Fi SSID| Wokwi-GUEST
Password| Empty

Published JSON message:

{
  "timestamp": 12345,
  "acceleration_x": 0.98
}

- "timestamp": Time in milliseconds since ESP32 started.
- "acceleration_x": X-axis acceleration reading from MPU6050.

7. Offline Buffering and Reconnection

- Sensor readings are transferred to the MQTT task using a FreeRTOS queue.
- The MQTT queue has a capacity of 50 readings.
- When the queue is full, the oldest reading is removed to make room for the latest reading.
- Wi-Fi and MQTT reconnection handling is implemented.
- MQTT publishing operates independently of sensor acquisition and flash logging.

8. Interrupt Handling

The push button is connected to GPIO 4.

- Configured using "INPUT_PULLUP".
- Uses a falling-edge interrupt.
- The interrupt service routine signals a binary semaphore.
- The button task processes the event.
- A 50 ms debounce delay is implemented.

9. Testing and Verification

Feature| Result
MPU6050 sensor readings| Verified
Five FreeRTOS tasks| Created
LittleFS initialization| Verified
Flash data logging| Verified
Log file rotation| Verified
Wi-Fi connection| Verified
MQTT broker connection| Verified
MQTT data publishing| Verified
External MQTT subscriber reception| Verified
Button interrupt| Verified

10. External MQTT Verification

MQTT Explorer was used as an external MQTT subscriber to verify the published sensor data.

The subscriber connected to the HiveMQ broker and received messages from:

"altrion/sensorhub/esp32/test01"

The received JSON messages contained the "timestamp" and "acceleration_x" fields, confirming successful end-to-end MQTT communication.

11. Timing and Memory Configuration

Parameter| Configuration
Sensor sampling interval| 1000 ms
Button debounce delay| 50 ms
LittleFS log rotation threshold| 2048 bytes
Sensor queue capacity| 50
MQTT queue capacity| 50

Task stack allocations:

Task| Stack allocation
Sensor task| 4096
Logging task| 4096
MQTT task| 6144
LED task| 2048
Button task| 2048

These values represent configured stack allocations, not measured runtime memory usage.


12. Wokwi Simulation

The project was developed and tested using the Wokwi ESP32 simulator.

Wokwi Project:
https://wokwi.com/projects/483650995579975681


13. Screenshots and Evidence

The following screenshots are included in the Week 3 project folder:

1. week3_circuit_output.jpeg – Shows the ESP32 circuit and Serial Monitor output, including sensor readings, LittleFS logging and MQTT publishing.
2. week3_mqtt_payload.jpeg – Shows MQTT Explorer receiving sensor data, including the timestamp and acceleration_x values.


14. Conclusion

Week 3 extends the Multitasking Sensor Hub with persistent flash storage and wireless MQTT communication. The project demonstrates concurrent FreeRTOS task execution, interrupt-driven input handling, LittleFS logging, log rotation, queue-based data handling and successful external MQTT data reception.
