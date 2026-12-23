### ESP32 & Firebase Environment Monitor

A small IoT project built with an ESP32, a DHT11 sensor, and Firebase Realtime Database to track room temperature and humidity and toggle the onboard LED remotely from a browser.

You can check the live dashboard on [GitHub Pages](https://gorkemkk.github.io/esp32-firebase-ortam-izleme/).

### What it does

Every 2 seconds, the ESP32 reads temperature (°C) and relative humidity (%) from the DHT11 sensor and writes them to Firebase Realtime Database under `/Ortam/Sicaklik` and `/Ortam/Nem`.

On the same loop, it checks `/Led_Durumu` (`"acik"` or `"kapali"`) and switches the onboard LED on `GPIO 2` accordingly.

The web dashboard is a single `index.html` file with no build step or backend server required. It connects directly to Firebase to show live readings, connection status, the last update time, and buttons to toggle the LED.

### Hardware wiring

| Component | Pin | ESP32 Pin |
| --- | --- | --- |
| DHT11 | VCC (+) | `3V3` |
| DHT11 | GND (-) | `GND` |
| DHT11 | DATA | `GPIO 4 (D4)` |
| Onboard LED | - | `GPIO 2 (D2)` |

### Setup

Create a project in the [Firebase Console](https://console.firebase.google.com/), enable Realtime Database, and copy your database URL.

In the Arduino IDE Library Manager, install `FirebaseClient` (Mobizt) and `DHT sensor library` (Adafruit). Copy `firmware/sicaklik_nem/config.example.h` to `firmware/sicaklik_nem/config.h` and enter your Wi-Fi credentials along with `DATABASE_URL`. The `config.h` file is listed in `.gitignore`, so it stays local.

Open `firmware/sicaklik_nem/sicaklik_nem.ino` in Arduino IDE and flash it to your ESP32 board. For the web panel, update `databaseURL` inside `index.html` with your database address and open the file in a browser or publish it with GitHub Pages.

### License

Released under the [MIT License](LICENSE).
