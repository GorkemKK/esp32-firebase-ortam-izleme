### ESP32 & Firebase Environment Monitor

<p align="center">
  <img alt="ESP32" src="https://img.shields.io/badge/ESP32-E7352C?logo=espressif&logoColor=white">
  <img alt="C++ / Arduino" src="https://img.shields.io/badge/C%2B%2B-Arduino-00979D?logo=arduino&logoColor=white">
  <img alt="DHT11" src="https://img.shields.io/badge/Sensor-DHT11-4A90E2">
  <img alt="Firebase RTDB" src="https://img.shields.io/badge/Firebase-RTDB-FFCA28?logo=firebase&logoColor=black">
  <img alt="HTML5 / JS" src="https://img.shields.io/badge/Web-HTML5%20%2F%20JS-E34F26?logo=html5&logoColor=white">
  <br>
  <img alt="Auth Email/Password" src="https://img.shields.io/badge/Auth-Email%2FPassword-111111">
  <a href="LICENSE"><img alt="License MIT" src="https://img.shields.io/badge/License-MIT-brightgreen"></a>
</p>

A small IoT project built with an ESP32, a DHT11 sensor, and Firebase Realtime Database to track room temperature and humidity and toggle the onboard LED remotely from a browser.

### What it does

Every 2 seconds, the ESP32 reads temperature (°C) and relative humidity (%) from the DHT11 sensor and writes them atomically to `/Ortam` along with a Firebase server timestamp (`UpdatedAt`).

On the same loop, it reads `/Led_Durumu` (`"acik"` or `"kapali"`) and switches the onboard LED on `GPIO 2` accordingly.

The web dashboard is a single `index.html` file with no build step or backend server required. Both the ESP32 and the browser sign in with Firebase Email/Password authentication. The status badge reflects whether the ESP32 has reported a reading within the last 10 seconds based on the server timestamp in `/Ortam/UpdatedAt` (adjusted with `.info/serverTimeOffset`), rather than just the browser's connection to Firebase. If the device stops sending updates, the badge switches to offline and the displayed reading is marked stale along with its actual last-seen timestamp.

### Hardware wiring

| Component | Pin | ESP32 Pin |
| --- | --- | --- |
| DHT11 | VCC (+) | `3V3` |
| DHT11 | GND (-) | `GND` |
| DHT11 | DATA | `GPIO 4 (D4)` |
| Onboard LED | - | `GPIO 2 (D2)` |

### Setup

Create a project in the [Firebase Console](https://console.firebase.google.com/), enable Realtime Database, and enable Email/Password under Authentication. Create user accounts in the Authentication console (you can use separate accounts for the ESP32 and the web dashboard, or one account for both) and note their User UIDs along with your project's Web API Key and Realtime Database URL.

Copy the rules from `database.rules.json` into Realtime Database Rules in the Firebase Console, replace `YOUR_ESP32_UID` and `YOUR_WEB_USER_UID` with your actual UIDs, and publish them. Pinning UIDs in the rules ensures nobody else can read or write your database even if they know the database URL and Web API key.

In the Arduino IDE Library Manager, install `FirebaseClient` (Mobizt) and `DHT sensor library` (Adafruit). Copy `firmware/sicaklik_nem/config.example.h` to `firmware/sicaklik_nem/config.h` and fill in your Wi-Fi credentials, `DATABASE_URL`, `API_KEY`, `USER_EMAIL`, and `USER_PASSWORD`. The `config.h` file is listed in `.gitignore`, so it stays local. Open `firmware/sicaklik_nem/sicaklik_nem.ino` in Arduino IDE and flash it to your ESP32.

For the web panel, open `index.html` locally or through GitHub Pages and enter your Firebase Web API Key, Realtime Database URL, email, and password on the sign-in screen. The API key and database URL are saved locally in your browser so you only need to enter them once, while passwords are never stored in `localStorage`.

### License

Released under the [MIT License](LICENSE).
