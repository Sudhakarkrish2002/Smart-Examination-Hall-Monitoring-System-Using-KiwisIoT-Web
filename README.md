# Smart Examination Hall Monitoring System Using IoT

## 1. Project Overview

The Smart Examination Hall Monitoring System is an IoT-based prototype designed to monitor student attendance, environmental conditions and motion activity within an examination hall. The system uses NodeMCU ESP8266, RFID RC522, DHT11, HC-SR04 and PIR sensors.

Sensor data and RFID identification information are transmitted to the KiwisIoT platform, allowing real-time monitoring through a dashboard.

## 2. Objectives

- Automate student attendance identification using RFID.
- Monitor temperature and humidity in the examination hall.
- Measure distance using an ultrasonic sensor.
- Detect motion using a PIR sensor.
- Transmit sensor data to the KiwisIoT platform.
- Provide centralized real-time monitoring.

## 3. Hardware Components Required

| S.No. | Component | Quantity | Purpose |
|---|---|---|---|
| 1 | NodeMCU ESP8266 | 1 | Main controller with Wi-Fi connectivity |
| 2 | RFID RC522 | 1 | Reads RFID cards for student identification |
| 3 | RFID Cards | As required | Student identification cards |
| 4 | DHT11 Sensor | 1 | Measures temperature and humidity |
| 5 | HC-SR04 Ultrasonic Sensor | 1 | Measures distance |
| 6 | PIR Motion Sensor | 1 | Detects motion |
| 7 | Breadboard | 1 | Circuit prototyping |
| 8 | Jumper Wires | As required | Interconnecting components |
| 9 | USB Cable | 1 | Power supply and programming |

## 4. Hardware Connection

### A. RFID RC522 to NodeMCU

| RC522 Pin | NodeMCU Pin |
|---|---|
| SDA / SS | D8 (GPIO15) |
| SCK | D5 (GPIO14) |
| MOSI | D7 (GPIO13) |
| MISO | D6 (GPIO12) |
| RST | D3 (GPIO0) |
| VCC | 3.3V |
| GND | GND |
| IRQ | Not connected |

### B. DHT11 to NodeMCU

| DHT11 Pin | NodeMCU Pin |
|---|---|
| DATA | D4 (GPIO2) |
| VCC | 3.3V |
| GND | GND |

### C. PIR Sensor to NodeMCU

| PIR Pin | NodeMCU Pin |
|---|---|
| OUT | D1 (GPIO5) |
| VCC | Compatible module supply |
| GND | GND |

### D. HC-SR04 to NodeMCU

| HC-SR04 Pin | NodeMCU Pin |
|---|---|
| TRIG | D2 (GPIO4) |
| ECHO | D0 (GPIO16) |
| VCC | 5V |
| GND | GND |

> **Important:**
> - The HC-SR04 ECHO output may be 5V. Use a voltage divider to reduce it to a safe 3.3V level for the ESP8266.
> - The RFID RC522 operates at 3.3V.
> - Ensure all components share a common GND.
> - D3 and D4 are boot-sensitive ESP8266 pins; check the connected modules' startup states.

## 5. System Architecture

The system consists of four sensors connected to the NodeMCU ESP8266. The NodeMCU collects the data from each sensor, connects to Wi-Fi and transmits the information to the KiwisIoT platform.

The KiwisIoT dashboard displays the transmitted sensor data for monitoring and visualization.

### System Flow

1. Sensors collect data.
2. NodeMCU processes the sensor readings.
3. NodeMCU connects to Wi-Fi.
4. Sensor data is transmitted to KiwisIoT.
5. The dashboard displays live readings.

## 6. Working Principle

### RFID Attendance Identification

The RFID RC522 reads the UID of an RFID card when it is scanned. The card UID is transmitted to KiwisIoT for identification and logging.

### Temperature Monitoring

The DHT11 sensor measures the examination hall temperature and sends the temperature data to the KiwisIoT platform.

### Humidity Monitoring

The DHT11 measures humidity levels and transmits the humidity value to the dashboard.

### Distance Monitoring

The HC-SR04 ultrasonic sensor measures the distance between the sensor and a nearby object and transmits the measurement in centimeters.

### Motion Detection

The PIR sensor detects motion within its sensing area and sends the motion status to KiwisIoT.

### IoT Monitoring

The NodeMCU transmits sensor data to the KiwisIoT platform, where configured widgets display the readings.

## 7. Arduino IDE Setup

1. Install Arduino IDE.
2. Install the ESP8266 board package.
3. Select NodeMCU 1.0 (ESP-12E Module).
4. Install the required libraries.
5. Configure Wi-Fi credentials.
6. Configure the KiwisIoT connection details.
7. Upload the program to NodeMCU.

## 8. Required Libraries

| Library | Purpose |
|---|---|
| ESP8266WiFi | Wi-Fi connectivity |
| KiwisIoT | IoT platform communication |
| MFRC522 | RFID card reading |
| DHT Sensor Library | DHT11 data reading |

## 9. KiwisIoT Dashboard Configuration

Configure the following widgets on the KiwisIoT dashboard.

| Channel ID | Widget Name | Widget Type | Data |
|---|---|---|---|
| 0 | Temperature | Gauge | Temperature (°C) |
| 1 | Humidity | Gauge | Humidity (%) |
| 2 | Distance | Gauge | Distance (cm) |
| 3 | Motion Status | Indicator / LED | 0 or 1 |
| 4 | RFID Attendance | Text / Log | RFID UID |

### Widget Description

- **Temperature:** Displays the examination hall temperature.
- **Humidity:** Displays the humidity level.
- **Distance:** Displays the measured distance.
- **Motion Status:** Indicates motion detected or no motion.
- **RFID Attendance:** Displays the scanned RFID card UID.

## 10. Testing and Verification

| Test | Expected Result |
|---|---|
| Power on NodeMCU | System initializes |
| Wi-Fi connection | Connects to Wi-Fi |
| RFID card scan | Card UID is read |
| DHT11 sensor | Temperature and humidity displayed |
| HC-SR04 sensor | Distance displayed |
| PIR sensor | Motion status changes |
| KiwisIoT dashboard | Sensor values update |

## 11. Applications

- Examination hall monitoring
- Student attendance identification
- Classroom monitoring
- Smart campus systems
- Educational institution monitoring
- IoT-based environmental monitoring

## 12. Advantages

- Wireless monitoring.
- RFID-based attendance identification.
- Real-time sensor data visualization.
- Centralized IoT dashboard.
- Low-cost hardware implementation.
- Expandable system architecture.

## 13. Limitations

- RFID card UID alone cannot provide secure identity verification.
- DHT11 provides limited measurement accuracy.
- PIR detects motion but cannot identify a person.
- HC-SR04 measurements may vary based on the target surface and environment.
- Wi-Fi connectivity is required for cloud monitoring.

## 14. Future Enhancements

- Student attendance database integration.
- Attendance reports and exports.
- Notification and alert systems.
- Multiple examination hall monitoring.
- Camera integration with appropriate privacy safeguards.
- Event logging and review system.
- AI-based anomaly analysis with human review.

## 15. Conclusion

The Smart Examination Hall Monitoring System using IoT demonstrates how NodeMCU ESP8266, RFID RC522, DHT11, HC-SR04 and PIR sensors can be integrated with KiwisIoT for student attendance identification and examination hall monitoring.

The system provides real-time sensor monitoring and centralized data visualization, creating a foundation for further development of smart educational monitoring solutions.

Hackster link : https://www.hackster.io/sudhakarnatarajan501/smart-examination-hall-monitoring-system-using-kiwisiot-web-80fe16
