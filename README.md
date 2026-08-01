# ESP32-C3 Bluetooth Key Finder

A compact **Bluetooth Low Energy (BLE) based key finder** built using an ESP32-C3.

The device connects to a mobile application and provides visual, audible, and vibration alerts to help locate misplaced items such as keys, bags, or other personal belongings.

---

## Overview

The ESP32-C3 acts as a **BLE peripheral** and communicates wirelessly with a mobile device.

Commands sent from the mobile application can activate:

* **LED** — Visual indication
* **Buzzer** — Audible alert
* **Vibration Motor** — Vibration feedback

The device is powered by a rechargeable **Li-ion/Li-Po battery** using a **TP4056 charging module**, making the system portable and suitable for everyday use.

---

## Features

* Bluetooth Low Energy (BLE) communication
* Wireless control from a smartphone
* LED visual indication
* Buzzer alert
* Vibration alert
* Rechargeable battery
* Compact design suitable for a 3D-printed enclosure
* Low-cost hardware
* Automatic BLE advertising after disconnection

---

## Hardware Components

| Component            | Purpose                                    |
| -------------------- | ------------------------------------------ |
| ESP32-C3             | Main microcontroller and BLE communication |
| TP4056               | Li-ion/Li-Po battery charging              |
| Li-ion/Li-Po Battery | Portable power source                      |
| LED                  | Visual alert                               |
| Buzzer               | Audible alert                              |
| Coin Vibration Motor | Vibration alert                            |
| Resistors            | LED/current control                        |
| Capacitors           | Power filtering and noise suppression      |
| Perfboard            | Circuit assembly                           |
| 3D-Printed Enclosure | Device housing                             |

---

## Pin Configuration

| Component               | ESP32-C3 Pin |
| ----------------------- | -----------: |
| Buzzer                  |       GPIO 2 |
| LED                     |       GPIO 3 |
| Vibration Motor Control |       GPIO 7 |

---

## BLE Communication

The ESP32-C3 advertises itself using the following BLE device name:

```text
ESP32_KEY_FINDER
```

### Service UUID

```text
12345678-1234-1234-1234-123456789abc
```

### Characteristic UUID

```text
abcd1234-ab12-ab12-ab12-abcdef123456
```

The mobile application connects to the ESP32-C3 and sends commands through the BLE characteristic.

### Supported Commands

| Command   | Action                   |
| --------- | ------------------------ |
| `LED:1`   | Turn LED ON              |
| `LED:0`   | Turn LED OFF             |
| `BUZZ:1`  | Turn buzzer ON           |
| `BUZZ:0`  | Turn buzzer OFF          |
| `MOTOR:1` | Turn vibration motor ON  |
| `MOTOR:0` | Turn vibration motor OFF |
| `ALL:1`   | Turn all alerts ON       |
| `ALL:0`   | Turn all alerts OFF      |

---

## Working Principle

1. The ESP32-C3 powers on and initializes Bluetooth Low Energy.
2. The device begins advertising itself as `ESP32_KEY_FINDER`.
3. The smartphone discovers the key finder.
4. The mobile application establishes a BLE connection with the ESP32-C3.
5. The application sends a command through the BLE characteristic.
6. The ESP32-C3 receives and interprets the command.
7. The corresponding LED, buzzer, or vibration motor is activated or deactivated.
8. If the BLE connection is lost, the ESP32-C3 starts advertising again and waits for another connection.

---

## System Architecture

```text
                    Mobile Application
                           |
                           |
                 Bluetooth Low Energy
                           |
                           v
                       ESP32-C3
                           |
              +------------+------------+
              |            |            |
              v            v            v
             LED         Buzzer     Vibration
                                      Motor
```

The smartphone acts as the control interface, while the ESP32-C3 receives BLE commands and controls the connected output devices.

---

## Software

### ESP32 Firmware

The ESP32-C3 firmware is developed using the **Arduino framework**.

The firmware uses the following BLE libraries:

```cpp
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
```

These libraries are used to create the BLE server, service, characteristic, and connection handling functionality.

---

## Getting Started

### 1. Clone the Repository

Clone the repository to your computer:

```bash
git clone <repository-url>
```

Then navigate into the project directory:

```bash
cd ESP32-Key-Finder
```

### 2. Upload the Firmware

1. Connect the ESP32-C3 to your computer using USB.
2. Open the firmware in the Arduino IDE.
3. Select the appropriate ESP32-C3 board.
4. Select the correct COM/serial port.
5. Compile and upload the firmware.

### 3. Power the Device

Connect the Li-ion/Li-Po battery through the appropriate power and charging circuit.

The ESP32-C3 should power on and begin BLE advertising.

### 4. Connect Through Bluetooth

Open the mobile application and search for:

```text
ESP32_KEY_FINDER
```

Connect to the device through Bluetooth Low Energy.

### 5. Test the Alerts

Use the mobile application controls to test:

```text
LED
Buzzer
Vibration Motor
All Alerts
```

The corresponding component should activate when its command is received by the ESP32-C3.

---

## Project Structure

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
```

### Directory Description

* `firmware/` — Contains the ESP32-C3 Arduino firmware.
* `hardware/` — Contains circuit diagrams and hardware documentation.
* `enclosure/` — Contains the 3D-printable enclosure model.
* `images/` — Contains prototype and project images.
* `README.md` — Project documentation.

---

## Applications

The system can be used or extended for:

* Key finding
* Bag tracking
* Locating small personal belongings
* BLE-based proximity devices
* Portable alert systems
* IoT device prototyping

---

## Future Improvements

Possible future improvements include:

* BLE signal strength (RSSI) based distance estimation
* Out-of-range alerts
* Battery level monitoring
* Low-battery notification
* Deep-sleep mode for improved battery life
* Custom Android/iOS application
* Bidirectional phone and device finding
* Improved enclosure design
* PCB-based compact hardware design

---

## Author

**Metla Srinath**

B.Tech Computer Science and Engineering Internet of Things (IoT)


## License

This project is developed for **academic and educational purposes**.
