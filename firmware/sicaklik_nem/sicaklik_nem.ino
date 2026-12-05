#define ENABLE_USER_AUTH
#define ENABLE_DATABASE

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <FirebaseClient.h>
#include "DHT.h"
#include "config.h" // Hassas bilgileri buradan çeker

#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

#define LED_PIN 2

WiFiClientSecure ssl_client;
using AsyncClient = AsyncClientClass;
AsyncClient aClient(ssl_client);

FirebaseApp app;
RealtimeDatabase Database;
NoAuth noAuth;

unsigned long lastSendTime = 0;

void processData(AsyncResult &aResult) {
  if (!aResult.isResult()) return;
  if (aResult.isError()) {
    Serial.printf("Hata: %s (kod: %d)\n", aResult.error().message().c_str(), aResult.error().code());
  }
  if (aResult.available()) {
    if (aResult.uid() == "get_led") {
      String durum = aResult.c_str();
      durum.replace("\"", "");
      if (durum == "acik") {
        digitalWrite(LED_PIN, HIGH);
      } else if (durum == "kapali") {
        digitalWrite(LED_PIN, LOW);
      }
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Baglandi");

  ssl_client.setInsecure();

  initializeApp(aClient, app, getAuth(noAuth));
  app.getApp<RealtimeDatabase>(Database);
  Database.url(DATABASE_URL);
}

void loop() {
  app.loop();

  if (app.ready() && (millis() - lastSendTime > 2000)) {
    lastSendTime = millis();

    Database.get(aClient, "/Led_Durumu", processData, false, "get_led");

    float nem = dht.readHumidity();
    float sicaklik = dht.readTemperature();

    if (!isnan(nem) && !isnan(sicaklik)) {
      Database.set<float>(aClient, "/Ortam/Sicaklik", sicaklik, processData, "set_temp");
      Database.set<float>(aClient, "/Ortam/Nem", nem, processData, "set_hum");
      Serial.printf("Gonderildi -> Sicaklik: %.1f C, Nem: %.1f %%\n", sicaklik, nem);
    } else {
      Serial.println("Sensor okuma hatasi");
    }
  }
}