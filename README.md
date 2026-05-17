# IoT-Based IV Drip Monitoring System

An automated, IoT-enabled healthcare solution designed to continuously monitor intravenous (IV) fluid levels using a load cell, calculate real-time depletion time, and send instant alerts to medical staff via MQTT and a dedicated Android application.

## 🚀 Key Features
* **Precise Weight Sensing:** Continuous IV fluid tracking via Load Cell and calibration using reference weights.
* **Low-Latency Alerts:** Instant push notifications on critical threshold breach (< 10% fluid remaining).
* **Wireless Telemetry:** ESP8266-powered Wi-Fi alert pipeline utilizing MQTT protocol for reliable messaging.
* **Android Dashboard:** Custom mobile app for real-time remote monitoring of multiple drip sessions.

## 🛠️ Tech Stack & Components
* **Microcontrollers:** Arduino Uno, ESP8266 (Wi-Fi Module)
* **Sensors & Actuators:** HX711 Load Cell Amplifier, Load Cell Sensor
* **Protocols:** MQTT, UART (Serial communication between Uno and ESP8266)
* **Software/Tools:** Embedded C (Arduino IDE), Android Studio (Java/Kotlin), MQTT Broker (e.g., HiveMQ / Mosquitto)

## 📐 System Architecture
`[Insert a block diagram or flowchart showing: Load Cell -> Arduino Uno -> ESP8266 -> MQTT Broker -> Android App]`

## 🔧 Hardware Setup & Pin Mapping
| Component | Arduino Uno Pin | ESP8266 Pin | Description |
|---|---|---|---|
| HX711 DT | A0 | - | Load Cell Data |
| HX711 SCK | A1 | - | Load Cell Clock |
| ESP8266 RX | Pin 3 (SoftwareSerial) | TX | Serial Communication |
| ESP8266 TX | Pin 2 (SoftwareSerial) | RX | Serial Communication |

## 💻 Installation & Usage
1. **Firmware Flash:**
   * Open `firmware/arduino-main/arduino-main.ino` in Arduino IDE, install `HX711` library, and flash to Arduino Uno.
   * Open `firmware/esp8266-wifi/config.h`, update your Wi-Fi/MQTT credentials, and flash to ESP8266.
2. **Mobile App:**
   * Build the APK from the `mobile-app/` folder and install it on an Android device.
3. **Run:**
   * Power up the hardware. Calibrate the load cell and monitor live logs via Serial Monitor or the Android App.

## 📊 Validation & Testing
* System tested across multiple simulated drip sessions with 100% critical alert delivery success rate.
* Calibration verified against standard reference weights to ensure precision.
