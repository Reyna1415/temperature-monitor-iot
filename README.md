# Temperature Monitoring System

*(Leer en [Español](README-es.MD))*

Low-cost embedded system for monitoring temperature, featuring local visualization (LCD), wireless transmission over 433 MHz RF, and data publishing to a web page via ESP8266.

## Description

This project implements a network of sensor nodes that measure temperature using DS18B20 digital sensors. Data is sent via radio frequency to a central receiver node, which displays it on a 16x2 LCD and publishes it on an embedded web server accessible from any device connected to the network. 

## Key Features

- Temperature reading with DS18B20 sensors (1-Wire protocol).
- Simplex wireless transmission at 433 MHz (FS1000A / XY-MK-5V modules).
- Local visualization on a 16x2 LCD with I2C interface.
- Embedded web server on ESP8266 for remote data access.
- Support for multiple nodes (bit-based addressing).
- Three-stage architecture: local measurement, wireless centralization, and cloud publishing.

## Hardware Used

| Component | Function |
|-----------|----------|
| Arduino Mega 2560 | Main microcontroller of the sensor node |
| ESP8266 (ESP-12E / NodeMCU) | Central node with WiFi and web server |
| DS18B20 Sensor | Digital temperature measurement |
| 433 MHz RF Modules (FS1000A / XY-MK-5V) | Simplex wireless link |
| 16x2 LCD with I2C module | Local visualization |
| ESP32 Module (reference) | Alternative evaluated for nodes |

## System Architecture

![System Architecture Diagram](docs/temperature-monitor-iot.drawio.svg)

### System Stages

1. **Local measurement:** temperature capture and LCD visualization.
2. **Wireless centralization:** data sent via RF to a central node with greater coverage.
3. **Cloud publishing:** the ESP8266 exposes data on a web page accessible from any device with an Internet connection.

### Transmission Algorithm and Collision Avoidance

In the transmitter node's firmware design, a random backoff algorithm based on a **negative exponential distribution** (the `ran_expo` function in the code) was implemented to calculate the time interval between each data transmission.

This technique, inspired by Mesh network simulations and multiple-access protocols like ALOHA, is essential in telecommunications systems. Since the 433 MHz radio frequency modules operate on a single channel (simplex), if two or more nodes attempt to transmit at the exact same time, data packets collide and are lost.

By using the exponential distribution, the transmission times of each node are guaranteed to be random and asynchronous, drastically minimizing the probability of over-the-air collisions and ensuring that the receiver node (ESP8266) can reliably decode the data.

## Dependencies and Libraries

To compile this project, the following libraries must be installed via the Arduino IDE Library Manager or from the author's repository:

**For the Transmitter Node (Arduino Mega):**
- `LiquidCrystal_I2C` (Frank de Brabander)
- `OneWire` (Paul Stoffregen)
- `RCSwitch` (Sui Xin)

**For the Receiver Node (ESP8266):**
- `LiquidCrystal_I2C` (Frank de Brabander)
- `RCSwitch` (Sui Xin)
- `ESP8266WiFi` (Included in the ESP8266 core)
- `ESP8266WebServer` (Included in the ESP8266 core)

## Repository Structure

```text
.
├── README.md
├── README-es.md
├── docs/
│   └── temperature-monitor-iot.drawio.svg
└── firmware/
    ├── transmitter_node/
    │   └── transmitter_node.ino
    └── receiver_node/
        └── receiver_node.ino