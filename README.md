ESP32-Based Environmental Monitoring and Alert System

Project Overview

An ESP32-based environmental monitoring system designed to monitor temperature, humidity and air quality using sensors. The system uses FreeRTOS for multitasking and generates alerts when monitored parameters exceed predefined thresholds.

The project also includes a custom PCB designed using KiCad and a virtual circuit simulation using Wokwi.

Features

* Real-time temperature and humidity monitoring.
* Air quality monitoring.
* Multitasking using FreeRTOS.
* OLED display for sensor readings.
* LED and buzzer-based alert mechanism.
* Custom PCB design using KiCad.
* Virtual hardware simulation using Wokwi.

Components and Technologies

Component	Purpose
ESP32 DevKit	Main controller
DHT22	Temperature and humidity sensing
MQ-135	Air quality sensing
OLED Display	Displaying sensor readings
LEDs	Visual alerts
Buzzer	Audible alerts


Component        ESP32 GPIO

DHT22 data     GPIO 4
MQ-135 analog  GPIO 34
OLED SDA       GPIO 21
OLED SCL       GPIO 22
Green LED      GPIO 18
Red LED        GPIO 19
Buzzer         GPIO 23


Software and Tools

* Arduino IDE
* FreeRTOS
* KiCad
* Wokwi

System Architecture


```mermaid
flowchart TD
    A[DHT22 Sensor] --> B[DHT22 Task]
    C[MQ-135 Sensor] --> D[Air Quality Task]

    B --> E[dhtQueue]
    D --> F[airQueue]

    E --> G[Alert Task]
    F --> G

    G --> H[LED Indicators]
    G --> I[Buzzer]

    B --> J[OLED Display]
    D --> J
```
1. Sensors collect environmental data.
2. ESP32 reads and processes sensor values.
3. FreeRTOS manages independent monitoring and alert tasks.
4. Sensor readings are displayed on the OLED.
5. Alerts are generated when predefined thresholds are exceeded.

FreeRTOS Task Architecture

The ESP32 uses FreeRTOS multitasking to handle different operations independently.

Tasks

1. DHT22 Task
    * Reads temperature and humidity.
    * Sends sensor readings to the DHT data queue.
2. Air Quality Task
    * Reads analog values from the MQ-135 sensor.
    * Sends readings to the air quality queue.
3. Alert Task
    * Processes sensor readings.
    * Checks values against predefined thresholds.
    * Controls the LEDs and buzzer when alert conditions are detected.

Inter-Task Communication

FreeRTOS queues are used to transfer sensor readings between tasks.

* dhtQueue
* airQueue

This approach separates sensor acquisition from alert processing and helps organize the firmware into independent tasks.

PCB Design

The custom PCB was designed using KiCad, including component placement, routing, design rule checking and Gerber generation.

Simulation

The system was developed and tested in a virtual environment using Wokwi.

Repository Structure

* Firmware/ - ESP32 source code.
* PCB_Design/ - KiCad schematic, PCB layout and Gerber files.
* Simulation/ - Wokwi simulation files.
* Images/ - Project screenshots.

Project Status

* Firmware development and virtual simulation.
* PCB schematic and layout design completed.
* DRC verification completed.
* Gerber and drill files generated and verified.

Note: Physical PCB fabrication and hardware validation are not yet completed.

Future Improvements

* Physical PCB fabrication and testing.
* Sensor calibration and accuracy validation.
* Further optimization of FreeRTOS task scheduling.
* Data logging and remote monitoring.

## Project Gallery

### PCB Layout
![PCB Layout](./Images/pcb-layout.png)

### 3D PCB View
![3D PCB](./Images/pcb_3d.png)

### Circuit Schematic
![Schematic](./Images/schamatic.png.png)

### Wokwi Simulation
![Wokwi Simulation](./Images/wokwi_simulation.png)
Author

Electrical and Computer Science Student
VIT Chennai
