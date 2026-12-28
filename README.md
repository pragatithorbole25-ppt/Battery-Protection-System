# 🔋 Battery Protection System

An Arduino Uno-based Battery Protection System designed to monitor battery voltage, current, and temperature continuously. The system uses sensor-based monitoring and relay-controlled protection to help prevent unsafe battery operating conditions.

## 📌 Project Overview

Batteries are widely used in electric vehicles, renewable energy storage systems, and portable electronic devices. However, overcharging, over-discharging, excessive current, and overheating can affect battery performance, lifespan, and safety.

This project develops a battery monitoring and protection prototype using an Arduino Uno. It continuously monitors important battery parameters and automatically disconnects the battery through a relay whenever the measured values cross predefined safety thresholds.

## 🎯 Objectives

- Monitor battery voltage during operation.
- Measure battery charging and discharging current.
- Monitor battery temperature continuously.
- Detect abnormal operating conditions.
- Automatically disconnect the battery using a relay during fault conditions.
- Display real-time parameter readings on an LCD.

## ⚙️ Hardware Components

| Sr. No. | Component | Function |
|---|---|---|
| 1 | Arduino Uno | Main controller |
| 2 | ACS712 Current Sensor | Measures battery current |
| 3 | Voltage Divider Circuit | Measures battery voltage |
| 4 | 100kΩ NTC Thermistor | Measures battery temperature |
| 5 | 16×2 LCD Display | Displays measured parameters |
| 6 | Relay Module | Disconnects battery during faults |
| 7 | Battery | Energy storage source |
| 8 | Connecting Wires | Electrical connections |
| 9 | Load (Bulb) | Demonstrates output operation |

## 🔄 Block Diagram

The system consists of three sensor inputs connected to the Arduino Uno. The controller processes the sensor readings and operates the relay and LCD display.

**System architecture:**

Voltage Sensor → Arduino Uno

Current Sensor → Arduino Uno

Temperature Sensor → Arduino Uno

Arduino Uno → Relay → Battery/Load Circuit

Arduino Uno → 16×2 LCD Display

## 🔌 Working Principle

1. The voltage sensor measures the battery terminal voltage using a voltage divider circuit.
2. The ACS712 current sensor measures the current flowing through the battery circuit.
3. The 100kΩ NTC thermistor monitors battery temperature.
4. The Arduino Uno receives the sensor signals and processes the measured values.
5. The measured parameters are displayed on the 16×2 LCD.
6. The Arduino compares the readings with predefined threshold values.
7. If any monitored parameter exceeds its specified limit, the Arduino switches the relay to disconnect the battery from the load.

## 🛡️ Protection Thresholds

The following threshold values are used in the Arduino program:

| Parameter | Protection Condition |
|---|---|
| Temperature | Above 40°C |
| Voltage | Below 10V |
| Current | Above 1A |

When the system operates within the programmed limits, the relay remains ON. When a fault condition is detected, the relay switches OFF.

## 💻 Software Requirements

- Arduino IDE
- Embedded C/C++ (Arduino programming)
- LiquidCrystal Library
- ACS712 Library

## 📷 Hardware Implementation

The project is implemented as a working hardware prototype using an Arduino Uno, voltage sensor, current sensor, temperature sensor, LCD display, relay, battery and load.

*Hardware prototype photographs and circuit diagram can be added to this section.*

## 🌟 Key Features

- Real-time battery voltage monitoring.
- Continuous current measurement.
- Battery temperature monitoring.
- Automatic relay-based protection.
- LCD-based parameter display.
- Microcontroller-based monitoring and control.
- Low-cost hardware implementation.

## 🏭 Applications

- Electric Vehicles (EVs)
- Hybrid Electric Vehicles (HEVs)
- Plug-in Hybrid Electric Vehicles (PHEVs)
- Battery Energy Storage Systems
- Renewable Energy Storage
- Portable Electronic Devices

## 🚀 Future Scope

- Integration of IoT-based remote battery monitoring.
- Implementation of State of Charge (SOC) estimation.
- Development of advanced Battery Management Systems (BMS).
- Wireless monitoring using GSM or Wi-Fi.
- Improved temperature management and cooling systems.
- Integration of advanced fault detection algorithms.

## ✅ Conclusion

The Battery Protection System demonstrates a microcontroller-based approach to battery monitoring and protection. By continuously measuring voltage, current, and temperature, the system can identify abnormal operating conditions and disconnect the battery using a relay.

This project provides practical knowledge of Arduino programming, sensor interfacing, embedded systems, and electrical protection techniques. It can serve as a foundation for developing more advanced battery management systems for electric vehicles and energy storage applications.

## 👩‍💻 Project Information

**Project Title:** Battery Protection System

**Controller:** Arduino Uno

**Department:** Electrical Engineering

**Programming Platform:** Arduino IDE

**Repository:** Battery-Protection-System

## 📊 Project Diagrams

### 1. System Block Diagram
![Block Diagram](block-diagram-clear.png)

### 2. Circuit Diagram
![Circuit Diagram](circuit-diagram-clear.png)

### 3. Hardware Prototype
![Hardware Prototype](hardware-prototype-clear.png)
