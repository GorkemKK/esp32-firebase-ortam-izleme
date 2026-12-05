# 🌤️ ESP32 & Firebase IoT Ortam İzleme ve Kontrol Sistemi

ESP32 mikrodenetleyicisi, DHT11 sıcaklık/nem sensörü ve Firebase Realtime Database kullanılarak geliştirilmiş gerçek zamanlı ortam izleme ve uzaktan LED kontrol projesi.

## 🚀 Özellikler
* **Canlı Veri Takibi:** Ortam sıcaklığı (°C) ve nem (%) değerlerini 2 saniyede bir Firebase Realtime Database'e aktarır.
* **Uzaktan Kontrol:** Web arayüzü üzerinden ESP32 üzerindeki dahili LED'i (GPIO 2) gecikmesiz olarak açıp kapatır.
* **Responsive Arayüz:** Mobil ve masaüstü tarayıcılarla uyumlu karanlık tema kontrol paneli.

## 📁 Klasör Yapısı

```text
esp32-firebase-ortam-izleme/
├── firmware/
│   └── sicaklik_nem/
│       ├── sicaklik_nem.ino
│       └── config.example.h
├── index.html
├── .gitignore
└── README.md
```

## 🛠️ Donanım ve Pin Bağlantıları

| Bileşen | Pin | ESP32 Pini |
| :--- | :--- | :--- |
| **DHT11** | VCC (+) | `3V3` |
| **DHT11** | GND (-) | `GND` |
| **DHT11** | DATA (Out) | `GPIO 4 (D4)` |
| **Dahili LED** | - | `GPIO 2 (D2)` |

## 📦 Kurulum

### 1. Firebase Ayarları
1. [Firebase Console](https://console.firebase.google.com/) üzerinden yeni bir proje oluşturun.
2. **Realtime Database** oluşturun (ABD sunucusu `us-central1` önerilir).
3. Veritabanı URL'sini kopyalayın.

### 2. ESP32 Yazılımı (Firmware)
1. Arduino IDE Kütüphane Yöneticisi'nden şu kütüphaneleri kurun:
   * `FirebaseClient` (Mobizt)
   * `DHT sensor library` (Adafruit)
2. `firmware/sicaklik_nem/config.example.h` dosyasını aynı klasörde `config.h` adıyla kopyalayın ve kendi Wi-Fi ile Firebase bilgilerinizi girin.
3. `firmware/sicaklik_nem/sicaklik_nem.ino` dosyasını Arduino IDE ile açıp ESP32 kartına yükleyin.

### 3. Web Arayüzü
1. `index.html` dosyasındaki `databaseURL` alanına kendi Firebase Realtime Database adresinizi yazın.
2. Dosyayı tarayıcıda açın veya **GitHub Pages** üzerinden yayınlayın.
