Week 4 – Watchdog, Stack Monitoring and Soak Testing

Project Overview

This project extends the Multitasking Sensor Hub using ESP32 and FreeRTOS.

Week 4 focuses on system reliability, fault detection, recovery, stack monitoring and long-duration testing.

Objectives

- Enable the ESP32 Task Watchdog Timer.
- Detect simulated task failures using heartbeat monitoring.
- Recover the system when a task becomes unresponsive.
- Monitor FreeRTOS task stack high-water marks.
- Measure heap memory usage.
- Perform a one-hour continuous soak test.
- Track dropped sensor readings and Wi-Fi/MQTT reconnections.

Hardware Components

- ESP32 DevKit
- MPU6050 Accelerometer and Gyroscope
- Push Button
- LED
- 220Ω Resistor

Circuit Connections

Component| ESP32 GPIO
MPU6050 SDA| GPIO 21
MPU6050 SCL| GPIO 22
Push Button| GPIO 4
LED| GPIO 2

MPU6050 VCC is connected to 3.3V and GND to GND. The push button uses INPUT_PULLUP. The LED is connected through a 220Ω resistor.

FreeRTOS Task Architecture

The system uses six FreeRTOS tasks.

Task| Priority| Function
Sensor Task| 3| Reads MPU6050 data every second
Logging Task| 2| Stores sensor readings in LittleFS
MQTT Task| 2| Publishes sensor data using MQTT
LED Task| 1| Generates LED heartbeat
Button Task| 2| Handles button events using a semaphore
Watchdog Task| 4| Monitors task heartbeats and system health

Watchdog Implementation

The ESP32 Task Watchdog Timer is configured with an 8-second timeout.

The watchdog monitor checks the sensor and LED task heartbeats every two seconds.

If a heartbeat stops:

1. The watchdog detects the missing heartbeat.
2. Watchdog feeding is withheld.
3. The Task Watchdog triggers a system reset.
4. A fallback restart is available if the platform does not automatically reset.

A simulated sensor failure can be activated by entering "H" in the Serial Monitor.

Stack Monitoring

The function "uxTaskGetStackHighWaterMark()" is used to monitor the minimum remaining stack space of each task.

Stack usage is printed every 60 seconds.

The report includes:

- Sensor Task
- Logging Task
- MQTT Task
- LED Task
- Button Task
- Watchdog Task

Memory Monitoring

The project monitors:

- Current free heap memory using "ESP.getFreeHeap()".
- Minimum free heap memory using "ESP.getMinFreeHeap()".
- Minimum remaining task stack space.

One-Hour Soak Test

The system is designed to run continuously for one hour.

The final report includes:

- Log queue dropped readings
- MQTT queue dropped readings
- Wi-Fi reconnections
- MQTT reconnections
- Current free heap
- Minimum free heap
- Task stack high-water marks

Soak Test Status: Pending completion and actual result collection.

Testing and Validation

Test| Status
ESP32 initialization| Passed
MPU6050 initialization| Passed
LittleFS logging| Passed
Wi-Fi connection| Passed
MQTT publishing| Passed
Watchdog heartbeat monitoring| Passed
Simulated hang detection| Passed
Watchdog-triggered system reset| Passed
Task stack monitoring| Passed
One-hour soak test| Pending

Screenshots

The following screenshots will be added as testing evidence:

Screenshot filename| Description
"week4_circuit.png"| Complete Wokwi circuit
"week4_watchdog_test.png"| Simulated hang detection and system reset
"week4_stackmonitor.png"| Stack high-water mark output
"soak_test_report.png"| Final one-hour soak-test report

Demo Video

Demo Video Link:

Tools and Technologies

- ESP32
- FreeRTOS
- Arduino Framework
- Wokwi Simulator
- MPU6050
- LittleFS
- Wi-Fi
- MQTT
- HiveMQ Public Broker
- ESP-IDF Task Watchdog API

Conclusion

Week 4 adds watchdog-based fault detection, recovery mechanisms, task stack monitoring and long-duration reliability testing to the Multitasking Sensor Hub.

These improvements make the system more reliable and improve its ability to detect and recover from task failures.
