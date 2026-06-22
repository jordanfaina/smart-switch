# Smart Switch

A non-destructive smart home retrofit solution that converts a traditional light switch into a Wi-Fi-enabled smart switch without requiring electrical modifications.

## Overview

The Smart Switch is designed to fit over an existing wall switch and physically toggle the switch using a servo motor. The system provides both local and remote control through an onboard push button and a web dashboard hosted on a Raspberry Pi.

The project combines embedded systems, networking, database management, and web development to create an affordable and accessible smart home solution.

---

## Features

* Non-destructive installation
* Physical push button control
* Wi-Fi connectivity
* MQTT communication
* Web dashboard control
* LED status indication
* Ambient light detection
* Event logging to MariaDB
* Remote monitoring and control
* Modular firmware architecture

---

## Hardware Components

| Component                | Purpose                             |
| ------------------------ | ----------------------------------- |
| ESP32                    | Main microcontroller                |
| Servo Motor              | Physically toggles the light switch |
| Push Button              | Local user input                    |
| LED                      | Status indicator                    |
| Photoresistor            | Detects ambient light               |
| Raspberry Pi 5           | Hosts backend services              |
| Traditional Light Switch | Existing switch being controlled    |

---

## Software Stack

### Embedded System

* Arduino Framework
* PlatformIO
* ESP32Servo
* PubSubClient

### Backend Services

* Raspberry Pi 5
* MQTT Broker (Mosquitto)
* MariaDB
* Docker

### Frontend

* HTML
* CSS
* JavaScript

### Development Tools

* Visual Studio Code
* GitHub
* Jira

---

## System Architecture

```text
Web Dashboard
       │
       ▼
Web Server
       │
       ▼
MQTT Broker
       │
       ▼
ESP32
       │
       ▼
Servo Motor
       │
       ▼
Traditional Light Switch
```

---

## Firmware Architecture

* Controller
* Initialize
* Toggle
* MQTTManager
* WifiManager

This modular architecture improves maintainability, testing, and scalability.

---

## Project Structure

```text
smart-switch/
│
├── include/
│   ├── Controller.h
│   ├── Initialize.h
│   ├── MQTTManager.h
│   ├── Toggle.h
│   ├── WifiManager.h
│   └── Pins.h
│
├── src/
│   ├── main.cpp
│   ├── Controller.cpp
│   ├── Initialize.cpp
│   ├── MQTTManager.cpp
│   ├── Toggle.cpp
│   └── WifiManager.cpp
│
├── test/
│
├── web-app/
│
└── README.md
```

---

## Initialization Sequence

1. Device powers on.
2. Wi-Fi connection is established.
3. MQTT connection is established.
4. Servo initializes to its default position.
5. LED triple flashes to indicate setup mode.
6. User presses the onboard button.
7. Photoresistor determines initial light state.
8. LED triple flashes again.
9. Device enters normal operating mode.

---

## Operation

The light switch may be controlled by:

* Physical push button
* Web dashboard

Whenever the switch state changes:

* Servo position changes.
* LED state updates.
* Dashboard status updates.
* MQTT messages are transmitted.
* Event data is stored in MariaDB.

---

## Database Logging

Each event records:

* Device ID
* Servo position
* Light state
* Trigger source
* Timestamp

---

## Testing

Testing included:

### Unit Testing

* Controller state verification
* Toggle functionality

### Integration Testing

* Button input
* Servo movement
* MQTT communication
* Database logging
* Dashboard interaction

### System Testing

* End-to-end operation
* Long-term stability
* Remote control functionality

---

## Future Improvements

* User authentication
* HTTPS support
* Mobile application
* Scheduling functionality
* Voice assistant integration
* Multiple device support
* Power monitoring

---

## Author

Jordan

Grand Canyon University

Software Engineering Program

---

## License

This project was developed for educational purposes as part of a software engineering capstone project.
