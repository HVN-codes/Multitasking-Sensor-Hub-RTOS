Week 4 – Multitasking Sensor Hub with FreeRTOS

Project Overview

This project implements a multitasking sensor hub using an ESP32 and FreeRTOS. It collects sensor data from an MPU6050, stores readings in LittleFS, publishes data through MQTT, and monitors task execution using the ESP32 Task Watchdog Timer.

The system also monitors task stack usage and heap memory to evaluate resource utilization and reliability.

Objectives

- Implement multitasking using FreeRTOS.
- Enable the Task Watchdog Timer (TWDT).
- Detect and recover from a simulated task hang.
- Monitor task stack high-water marks.
- Monitor available heap memory.
- Test system operation over an extended duration.
- Report dropped readings and network reconnections.

Hardware Components

- ESP32 DevKit
- MPU6050 accelerometer and gyroscope
- Push button
- LED
- 220Ω resistor
- Jumper wires

Circuit Connections

Component| ESP32 Pin
MPU6050 VCC| 3V3
MPU6050 GND| GND
MPU6050 SDA| GPIO 21
MPU6050 SCL| GPIO 22
Push Button| GPIO 4
LED| GPIO 2

The LED is connected in series with a 220Ω resistor.

FreeRTOS Task Architecture

The application uses six FreeRTOS tasks.

Task| Responsibility
sensorTask| Reads MPU6050 sensor data
loggingTask| Stores readings in LittleFS
mqttTask| Connects to MQTT and publishes sensor data
ledTask| Controls the LED heartbeat
buttonTask| Handles button events using a semaphore
watchdogTask| Monitors task heartbeats and watchdog status

Queues are used to transfer sensor readings between tasks.

Watchdog Implementation

The ESP32 Task Watchdog Timer (TWDT) is configured to detect tasks that stop making progress.

- Task heartbeats are monitored.
- A simulated hang can be triggered using the serial command "H".
- The watchdog detects the missing heartbeat.
- The recovery mechanism initiates a system restart.

Use the serial command "h" to disable the simulated hang mode, where supported by the running firmware.

Stack Monitoring

Task stack usage is monitored using:

"uxTaskGetStackHighWaterMark()"

The firmware periodically reports the stack high-water mark for each task. These values help identify tasks that may require larger stack allocations.

Heap Memory Monitoring

The firmware monitors available heap memory using ESP32 heap information functions.

The report includes:

- Current free heap.
- Minimum free heap observed.

These values help evaluate memory usage during operation.

One-Hour Soak Test

Status: Partially completed

The project was tested using the Wokwi online simulator.

During the extended test:

- Sensor readings continued to be generated.
- LittleFS logging continued successfully.
- MQTT communication worked initially.
- After approximately 8–10 minutes, the Wokwi Public IoT Gateway disconnected.
- MQTT reconnection attempts repeatedly failed with PubSubClient connection state "-2".
- Restarting the simulation restored connectivity temporarily.

The complete one-hour soak test could not be finished because the simulator's gateway connection was unstable.

The one-hour report therefore remains pending. No one-hour dropped-reading, reconnection, or memory statistics are claimed.

Testing and Validation

Test| Result
ESP32 initialization            | Passed
MPU6050 initialization          | Passed
LittleFS logging                | Passed
Log file rotation               | Passed
Initial Wi-Fi connection        | Passed
Initial MQTT connection         | Passed
MQTT message publishing         | Passed initially
MQTT reconnection during
gateway failure                 | Unstable
Watchdog heartbeat monitoring   | Demonstrated
Simulated hang detection        | Demonstrated
Watchdog recovery               | Demonstrated
Task stack monitoring           | Demonstrated
Heap memory monitoring          | Demonstrated
One-hour soak test              | Not completed - simulator gateway limitation

Simulation Limitations

The project was tested using the Wokwi online ESP32 simulator because physical ESP32 hardware was not available.

During extended testing, the Wokwi Public IoT Gateway unexpectedly disconnected. This interrupted the ESP32's external MQTT communication. Reconnection attempts from the firmware could not restore the gateway connection while it remained unavailable.

Local sensor processing and LittleFS logging continued during the observed MQTT failures.

Changing the MQTT broker did not resolve the issue because the interruption occurred at the Wokwi gateway connection.

Limitation: Continuous one-hour network operation could not be verified in the simulator. Testing with a physical ESP32 and a stable network is required for complete long-duration validation.

Screenshots and Evidence

The following screenshots document the project tests:

- "week4_circuit.jpeg" – Circuit setup
- "week4_watchdog_test.jpeg" – Watchdog monitoring and simulated hang
- "week4_stackmonitor.jpeg" – Task stack monitoring
- "soak_test_report.png" – Extended test and gateway disconnection evidence

Demo Video

YouTube Demo Link:
https://youtu.be/iAdyLWmJ_Gg?si=Tcrv6KFeMpxQjFkD

Simulation Link
https://wokwi.com/projects/483768712468790273

Tools and Technologies

- ESP32
- FreeRTOS
- Arduino IDE / Arduino framework
- Wokwi Simulator
- MPU6050
- LittleFS
- MQTT
- HiveMQ Public Broker
- MQTT Explorer
- C/C++

Conclusion

The project demonstrates multitasking with FreeRTOS, inter-task communication, sensor data acquisition, local file logging, MQTT communication, watchdog monitoring, and memory monitoring.

The watchdog and monitoring features were demonstrated during simulation. However, the complete one-hour soak test remains pending due to the Wokwi Public IoT Gateway disconnection observed during extended testing.
