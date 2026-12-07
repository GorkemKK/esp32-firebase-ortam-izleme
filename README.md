# ESP32 & Firebase Environment Monitor

Real-time temperature/humidity monitoring and remote LED control built with an ESP32, a DHT11 sensor, and Firebase Realtime Database.

## Features

- Reads ambient temperature (°C) and humidity (%) from a DHT11 sensor every 2 seconds and pushes updates to Firebase Realtime Database.
- Controls the ESP32 onboard LED (`GPIO 2`) remotely from a single-page web dashboard.
- Displays live connection status and last-updated timestamp in a responsive dark UI.

## Repository Structure

```text
esp32-firebase-ortam-izleme/
├── firmware/
│   └── sicaklik_nem/
│       ├── sicaklik_nem.ino
│       └── config.example.h
├── index.html
├── LICENSE
└── README.md
```

## Hardware Wiring

| Component | Pin | ESP32 Pin |
| --- | --- | --- |
| DHT11 | VCC (+) | `3V3` |
| DHT11 | GND (-) | `GND` |
| DHT11 | DATA | `GPIO 4 (D4)` |
| Onboard LED | - | `GPIO 2 (D2)` |

## Firebase Data Schema

The firmware and web dashboard communicate over the following Realtime Database paths:

- `/Ortam/Sicaklik` (`number`): Latest temperature reading in Celsius
- `/Ortam/Nem` (`number`): Latest relative humidity percentage
- `/Led_Durumu` (`string`): Target LED state (`"acik"` or `"kapali"`)

## Setup

### 1. Firebase

1. Create a project in the [Firebase Console](https://console.firebase.google.com/).
2. Enable **Realtime Database** and copy the database URL.

### 2. Firmware (ESP32)

1. Install the following libraries via the Arduino IDE Library Manager:
   - `FirebaseClient` (Mobizt)
   - `DHT sensor library` (Adafruit)
2. Copy `firmware/sicaklik_nem/config.example.h` to `firmware/sicaklik_nem/config.h` and fill in your Wi-Fi credentials and `DATABASE_URL` (`config.h` is ignored by Git).
3. Open `firmware/sicaklik_nem/sicaklik_nem.ino` in Arduino IDE and flash it to your ESP32 board.

### 3. Web Dashboard

1. Update `databaseURL` in `index.html` with your Firebase Realtime Database URL.
2. Open `index.html` in a browser or deploy it via GitHub Pages.

## License

This project is licensed under the [MIT License](LICENSE).
