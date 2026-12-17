Multitasking Sensor Hub with FreeRTOS (ESP32)

1. Project Description

This project implements a multitasking sensor hub using an ESP32 and FreeRTOS. It uses three independent tasks to read sensor data, blink an LED, and report system status through the Serial Monitor.

2. Hardware Components

- ESP32
- MPU6050 Accelerometer and Gyroscope
- LED
- 220-ohm resistor
- Pushbutton (included in the simulation)

3. Pin Connections

Component| ESP32 Pin
MPU6050 SDA| GPIO 21
MPU6050 SCL| GPIO 22
MPU6050 VCC| 3.3V
MPU6050 GND| GND
LED| GPIO 2
Pushbutton| GPIO 4

4. FreeRTOS Tasks

Task| Function| Priority| Period
Sensor Task| Reads MPU6050 data| 2| 1000 ms
LED Task| Toggles LED heartbeat| 1| 500 ms
Serial Task| Reports system status| 1| 2000 ms

5. Timing Measurement

Task periods were measured using "millis()" timestamps.

Task| Expected Period| Observed Period
Sensor Task| 1000 ms| 1000 ms
LED Task| 500 ms| 500 ms
Serial Task| 2000 ms| 2000 ms

6. Task Diagram

              ESP32
                |
          FreeRTOS Scheduler
                |
       +--------+--------+
       |        |        |
   Sensor     LED      Serial
    Task      Task      Task
   Priority 2 Priority 1 Priority 1
       |        |        |
    MPU6050    LED    Serial Monitor
       |        |        |
   1000 ms   500 ms   2000 ms

7. Delay Functions

The project uses "vTaskDelayUntil()" for periodic task execution instead of Arduino's "delay()" function.

8. Result

The three FreeRTOS tasks execute independently with their configured priorities and periodic intervals. Sensor readings, LED heartbeat, and serial status reporting were verified in the Wokwi simulation.

9. Simulation

Wokwi project link: [Add your Wokwi simulation link here]
