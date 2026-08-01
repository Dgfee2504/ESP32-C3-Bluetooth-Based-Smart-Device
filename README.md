#  ESP32-C3 Bluetooth Key Finder

A compact Bluetooth Low Energy (BLE) based key-finder built using an ESP32-C3.  
The device connects to a mobile application and provides visual, audible, and vibration alerts to help locate misplaced items.

## Overview

The ESP32-C3 acts as a BLE peripheral and communicates with a mobile device.  
Commands sent from the mobile application can activate:

-  LED — visual indication
-  Buzzer — audible alert
-  Vibration Motor — vibration feedback

The device is powered by a rechargeable Li-ion/Li-Po battery using a TP4056 charging module.

##  Features

- Bluetooth Low Energy communication
- Wireless control from a smartphone
- LED indication
- Buzzer alert
- Vibration alert
- Rechargeable battery
- Compact design suitable for a 3D-printed enclosure
- Low-cost hardware

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32-C3 | Main microcontroller + BLE |
| TP4056 | Li-ion battery charging |
| Li-ion/Li-Po Battery | Portable power source |
| LED | Visual alert |
| Buzzer | Audio alert |
| Coin Vibration Motor | Vibration alert |
| Resistors | LED/current control |
| Capacitors | Power filtering/noise suppression |
| Perfboard | Circuit assembly |
| 3D-printed enclosure | Device housing |

## 🔌 Pin Configuration

| Component | ESP32-C3 |
|---|---:|
| Buzzer | GPIO 2 |
| LED | GPIO 3 |
| Vibration Motor Control | GPIO 7 |

## 📡 BLE Communication

The ESP32-C3 advertises itself as:

`ESP32_KEY_FINDER`

### Service UUID

`12345678-1234-1234-1234-123456789abc`

### Characteristic UUID

`abcd1234-ab12-ab12-ab12-abcdef123456`

The mobile application sends commands to the ESP32 using the BLE characteristic.

### Commands

| Command | Action |
|---|---|
| `LED:1` | LED ON |
| `LED:0` | LED OFF |
| `BUZZ:1` | Buzzer ON |
| `BUZZ:0` | Buzzer OFF |
| `MOTOR:1` | Vibration ON |
| `MOTOR:0` | Vibration OFF |
| `ALL:1` | All alerts ON |
| `ALL:0` | All alerts OFF |

##  Working Principle

1. The ESP32-C3 powers on and starts BLE advertising.
2. The smartphone discovers the key finder.
3. The phone establishes a BLE connection.
4. The mobile application sends commands through the BLE characteristic.
5. The ESP32-C3 interprets the received command.
6. The corresponding LED, buzzer, or vibration alert is activated.
7. If the BLE connection is lost, the ESP32 starts advertising again.

## System Architecture

Phone Application
        │
        │ Bluetooth Low Energy
        ▼
     ESP32-C3
      /  |  \
     /   |   \
   LED Buzzer Vibration Motor

## 💻 Software

### ESP32 Firmware

The firmware is developed using the Arduino framework and uses:

- `BLEDevice.h`
- `BLEServer.h`
- `BLEUtils.h`
- `BLE2902.h`

##  Getting Started

### 1. Upload the firmware

Connect the ESP32-C3 to your computer through USB and upload the firmware using the Arduino IDE.

### 2. Power the device

Connect the battery/power circuit.

### 3. Connect through Bluetooth

Open the mobile application and search for:

`ESP32_KEY_FINDER`

### 4. Test the alerts

Use the application controls to activate the LED, buzzer, and vibration motor.

##  Project Structure

```text
ESP32-Key-Finder/
│
├── firmware/
│   └── key_finder.ino
│
├── hardware/
│   └── circuit_diagram.png
│
├── enclosure/
│   └── 3d_model.stl
│
├── images/
│   └── prototype.jpg
│
└── README.md


## Author  
**Metla Srinath**

B.Tech Computer Science and Engineering (Internet of Things)

## License

This project is developed for **academic and educational purposes**.
