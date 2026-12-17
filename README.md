Multitasking Sensor Hub with FreeRTOS (ESP32)

Project Overview

This project focuses on developing a multitasking sensor hub using the ESP32 microcontroller and FreeRTOS.

The system performs multiple operations simultaneously using independent tasks with different priorities and execution periods.

Hardware Components

- ESP32
- MPU6050 Accelerometer and Gyroscope
- LED
- 220-ohm resistor
- Pushbutton

Main Features

- Periodic sensor data acquisition
- LED heartbeat indication
- Periodic Serial Monitor reporting
- FreeRTOS task scheduling with different priorities
- Task execution period measurement

Project Structure

Multitasking-Sensor-Hub-FreeRTOS/
│
├── README.md
│
└── week1/
    ├── README.md
    ├── sketch.ino
    └── week1_circuit_and_timing.png

Weekly Progress

Week 1 – FreeRTOS Multitasking

- Created three independent FreeRTOS tasks.
- Implemented sensor reading, LED heartbeat and serial reporting.
- Used "vTaskDelayUntil()" for periodic execution.
- Measured task execution periods.
- Tested the implementation using Wokwi.

See the "Week 1 folder" (week1/) for source code, documentation and test results.

Tools Used

- ESP32
- Arduino IDE-compatible programming environment
- FreeRTOS
- Wokwi Simulator
- GitHub
