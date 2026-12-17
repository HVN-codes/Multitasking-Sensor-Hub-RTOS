Multitasking Sensor Hub with FreeRTOS (ESP32)

1. Project Description

This project implements a multitasking sensor hub using an ESP32 and FreeRTOS. It uses three independent tasks to read sensor data, blink an LED, and report system status through the Serial Monitor.

2. Hardware Components

- ESP32
- MPU6050 Accelerometer and Gyroscope
- LED
- 220-ohm resistor
- Pushbutton

3. Pin Connections

Component| ESP32 Pin
MPU6050 SDA| GPIO 21
MPU6050 SCL| GPIO 22
MPU6050 VCC| 3.3V
MPU6050 GND| GND
LED| GPIO 2
Pushbutton| GPIO 4

4. FreeRTOS Tasks

Three tasks are created using "xTaskCreate()".

Task| Function| Priority| Period
Sensor Task| Reads MPU6050 sensor data| 2| 1000 ms
LED Task| Toggles LED heartbeat| 1| 500 ms
Serial Task| Reports system status| 1| 2000 ms

5. Timing Measurement

Task execution periods are measured using "millis()" timestamps.

Task| Expected Period| Observed Period
Sensor Task| 1000 ms| 1000 ms
LED Task| 500 ms| 500 ms
Serial Task| 2000 ms| 2000 ms

6. Task Diagram

                 ESP32
                   |
           FreeRTOS Scheduler
                   |
        +----------+----------+
        |          |          |
    Sensor       LED        Serial
     Task        Task        Task
   Priority 2  Priority 1  Priority 1
        |          |          |
     MPU6050      LED     Serial Monitor
        |          |          |
     1000 ms    500 ms     2000 ms

7. Periodic Task Execution

The project uses "vTaskDelayUntil()" to execute tasks at regular intervals instead of using Arduino's "delay()" function.

8. Simulation and Results

The project was implemented and tested using Wokwi.

- MPU6050 sensor initialization was successful.
- Sensor readings were displayed in the Serial Monitor.
- LED heartbeat operated at a 500 ms period.
- Sensor task operated at a 1000 ms period.
- Serial reporting task operated at a 2000 ms period.

All three task periods were verified through timestamp measurements.

9. Screenshot

The circuit and Serial Monitor timing output are uploaded in this folder as "week1_circuit_and_timing.png".

10. Simulation Link

Add your Wokwi project link here.

11. Conclusion

The ESP32 successfully executed three independent FreeRTOS tasks with different priorities and periodic intervals. The project demonstrates basic multitasking and task timing measurement using FreeRTOS.
