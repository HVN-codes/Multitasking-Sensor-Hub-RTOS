Multitasking Sensor Hub with FreeRTOS (ESP32)

1. Project Overview

This project implements a multitasking sensor hub using an ESP32 microcontroller and FreeRTOS.

The system performs three independent operations simultaneously:

- MPU6050 sensor data acquisition.
- LED heartbeat indication.
- Periodic Serial Monitor reporting.

Each task has a different priority and execution period.

2. Hardware Components

- ESP32 Development Board
- MPU6050 Accelerometer and Gyroscope
- LED
- 220-ohm resistor
- Pushbutton

3. Pin Configuration and Connections

| Component | Component Pin | ESP32 Pin |
|---|---|---|
| MPU6050 | VCC | 3.3V |
| MPU6050 | GND | GND |
| MPU6050 | SDA | GPIO 21 |
| MPU6050 | SCL | GPIO 22 |
| LED | Anode (+) | GPIO 2 through 220 Ω resistor |
| LED | Cathode (-) | GND |
| Pushbutton | One terminal | GPIO 4 |
| Pushbutton | Other terminal | GND |

# GPIO Configuration

- GPIO 2: LED output.
- GPIO 21: I2C SDA.
- GPIO 22: I2C SCL.
- GPIO 4: Pushbutton connection.

I2C is initialized using `Wire.begin(21, 22)`.


4. FreeRTOS Task Implementation

Three independent tasks are created using `xTaskCreate()`.

| Task | Function | Priority | Execution Period |
|---|---|---:|---:|
| Sensor Task | Reads MPU6050 data | 2 | 1000 ms |
| LED Task | Toggles LED heartbeat | 1 | 500 ms |
| Serial Task | Reports system status | 1 | 2000 ms |

### Task Description

**1. Sensor Task**
- Reads acceleration data from the MPU6050.
- Displays sensor readings through the Serial Monitor.
- Executes every 1000 ms.

**2. LED Heartbeat Task**
- Toggles the LED ON and OFF.
- Executes every 500 ms.

**3. Serial Reporting Task**
- Displays ESP32 sensor hub running status.
- Executes every 2000 ms.

5. Task Scheduling and Timing Measurement

The project uses "vTaskDelayUntil()" for periodic task execution instead of Arduino's "delay()" function.

Task periods are measured using timestamps obtained through "millis()".

Task| Expected Period| Observed Period
Sensor Task| 1000 ms| 1000 ms
LED Task| 500 ms| 500 ms
Serial Task| 2000 ms| 2000 ms

6. FreeRTOS Task Diagram

                 ESP32
                   |
           FreeRTOS Scheduler
                   |
        +----------+----------+
        |          |          |
     Sensor       LED       Serial
      Task        Task       Task
   Priority 2  Priority 1  Priority 1
        |          |          |
     MPU6050      LED     Serial Monitor
        |          |          |
     1000 ms    500 ms     2000 ms

7. Simulation and Testing

The project was implemented and tested using the Wokwi simulator.

Observations

- MPU6050 sensor initialization was successful.
- Acceleration readings were displayed in the Serial Monitor.
- LED heartbeat operation was verified.
- Sensor task period was measured as 1000 ms.
- LED task period was measured as 500 ms.
- Serial task period was measured as 2000 ms.

All three task execution periods were verified through timestamp measurements.

8. Circuit and Timing Output

The circuit and Serial Monitor timing screenshot is available in the `week1` folder.

**File name:** `week1_circuit_and_timing.png`

9. Wokwi Simulation

Simulation Link: https://wokwi.com/projects/483623852537165825

10. Conclusion

The ESP32 successfully executes three independent FreeRTOS tasks with different priorities and periodic intervals. The project demonstrates multitasking, task scheduling, periodic execution and timing measurement using FreeRTOS.
