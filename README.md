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

Software and Tools

* Arduino IDE
* FreeRTOS
* KiCad
* Wokwi

System Architecture

1. Sensors collect environmental data.
2. ESP32 reads and processes sensor values.
3. FreeRTOS manages independent monitoring and alert tasks.
4. Sensor readings are displayed on the OLED.
5. Alerts are generated when predefined thresholds are exceeded.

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
