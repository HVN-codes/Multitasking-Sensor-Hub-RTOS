Week 2: Queues, Mutexes and Interrupts

Project

Multitasking Sensor Hub with FreeRTOS (ESP32)

Overview

This week extends the Week 1 sensor hub using FreeRTOS synchronization mechanisms to enable safe communication between concurrent tasks.

Components Used

- ESP32 DevKit
- MPU6050 accelerometer and gyroscope
- Pushbutton
- LED
- 220Ω resistor
- 
|-------|------|
Pin Connections

Component| ESP32 Pin
MPU6050 SDA| GPIO 21
MPU6050 SCL| GPIO 22
MPU6050 VCC| 3.3V
MPU6050 GND| GND
Pushbutton| GPIO 4
LED| GPIO 2
|------|------|
FreeRTOS Concepts Implemented

1. Queue

A FreeRTOS queue transfers sensor readings from the sensor task to the serial reporting task.

2. Mutex

A mutex protects shared Serial output. Two tasks demonstrate the difference between unprotected and protected access.

3. Binary Semaphore and Interrupt

A pushbutton interrupt on GPIO 4 gives a binary semaphore using "xSemaphoreGiveFromISR()". A separate task receives the semaphore and handles the button event.

4. LED Heartbeat

A separate task toggles the LED every 500 ms.

Task Summary

Task| Priority| Function
Sensor Task| 2| Reads MPU6050 and sends data to queue
LED Task| 1| Blinks LED
Serial Task| 1| Receives and reports sensor data
Button Task| 2| Handles interrupt event

Timing

- Sensor reading: 1000 ms
- LED heartbeat: 500 ms

Wokwi Simulation

Week 2 Wokwi Project: https://wokwi.com/projects/483630128613553153

Screenshot

The complete circuit diagram and Serial Monitor output are included in this folder as "week2_with_and_without_mutex.jpeg".

Learning Outcomes

- Implemented inter-task communication using FreeRTOS queues.
- Used mutexes to protect shared Serial access.
- Implemented interrupt-driven button handling using a binary semaphore.
- Observed the difference between synchronized and unsynchronized Serial output.
