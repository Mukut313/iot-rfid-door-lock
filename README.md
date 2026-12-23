# IoT RFID Door Lock

RFID access control that unlocks a solenoid for authorised cards and can also be opened from Blynk.

**Category:** IoT & Home Automation · **Board:** ESP32 DevKit

## Overview

An ESP32 reads 125 kHz cards from a serial RFID reader, compares them with two authorised numbers and releases the lock for five seconds. Status text and a remote unlock button are provided in Blynk.

## Features

- Two authorised cards
- Remote unlock from the app
- Access granted/denied messages on a Blynk LCD widget

## Components

| Qty | Component |
|----:|-----------|
| 1 | ESP32 DevKit |
| 1 | 125 kHz serial RFID reader (RDM6300 or EM-18) and cards |
| 1 | Relay module (active low) |
| 1 | 12 V solenoid lock and 12 V supply |
| 1 | 1N4007 flyback diode |

## Circuit

![RFID door lock wiring](docs/circuit.svg)

| Module | Module pin | ESP32 DevKit pin |
|---|---|---|
| RFID reader | TX | GPIO5 |
| RFID reader | VCC | VIN (5V) |
| RFID reader | GND | GND |
| Relay (lock) | IN | GPIO18 |
| Relay (lock) | VCC | VIN (5V) |
| Relay (lock) | GND | GND |

> **Power:** Lock on its own 12 V supply with a flyback diode across it.

## Software setup

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Install the **esp32 by Espressif Systems** package from *Boards Manager*.
3. Select **Tools → Board → ESP32 Dev Module**.

### Libraries

- Blynk
- EspSoftwareSerial

## Configuration

Create a template and device in [Blynk](https://blynk.cloud), then replace the placeholders at the top of the sketch:

```cpp
#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
// ...auth token, Wi-Fi name and password
```

Never commit real tokens or passwords to a public repository.

**Datastreams**

| Virtual pin | Purpose |
|---|---|
| V0 | LCD widget |
| V1 | Remote unlock switch |

Set `CardNumber` and `CardNumber2` to your own card IDs: scan a card and copy the `Card ID` printed in the serial monitor.

## Build and upload

1. Clone or download this repository.
2. Open `rfid_door_lock/rfid_door_lock.ino` in the Arduino IDE.
3. Install the libraries listed above with **Library Manager**.
4. Enter your Blynk, Wi-Fi and card details.
5. Select the board and port, then click **Upload**.

## Usage

Hold a card near the reader. An authorised card unlocks the door for 5 s.

## How it works

The reader’s frame is collected as text; characters 1–10 form the card ID.

## Repository layout

```
iot-rfid-door-lock/
├── docs/
│   └── circuit.svg
├── rfid_door_lock/
│   └── rfid_door_lock.ino
├── .gitignore
└── README.md
```

## Troubleshooting

| Problem | Check |
|---|---|
| Never connects to Wi-Fi | ESP boards support 2.4 GHz only; check name and password. |
| Device offline in Blynk | Template ID and auth token must belong to the same device. |

## Known limitations

- 125 kHz card IDs can be cloned; do not use this to protect anything valuable.

## Safety

Always provide a way to open the door from inside that does not depend on the electronics.

## Author

[Mukut313](https://github.com/Mukut313)
