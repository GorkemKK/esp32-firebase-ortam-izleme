#define ENABLE_USER_AUTH
#define ENABLE_DATABASE

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <FirebaseClient.h>
#include "DHT.h"
#include "config.h"

#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

#define LED_PIN 2

WiFiClientSecure ssl_client;
using AsyncClient = AsyncClientClass;
AsyncClient aClient(ssl_client);

UserAuth userAuth(API_KEY, USER_EMAIL, USER_PASSWORD);
FirebaseApp app;
RealtimeDatabase Database;

unsigned long lastSendTime = 0;

void processData(AsyncResult &aResult) {
  if (!aResult.isResult()) return;
  if (aResult.isError()) {
    Serial.printf("Firebase error (%s): %s (code: %d)\n",
                  aResult.uid().c_str(),
                  aResult.error().message().c_str(),
                  aResult.error().code());
    return;
  }
  if (aResult.available()) {
    if (aResult.uid() == "get_led") {
      String state = aResult.c_str();
      state.replace("\"", "");
      if (state == "acik") {
        digitalWrite(LED_PIN, HIGH);
      } else if (state == "kapali") {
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
  Serial.println("\nWiFi connected");

  ssl_client.setInsecure();

  initializeApp(aClient, app, getAuth(userAuth), processData, "authTask");
  app.getApp<RealtimeDatabase>(Database);
  Database.url(DATABASE_URL);
}

void loop() {
  app.loop();

  if (app.ready() && (millis() - lastSendTime > 2000)) {
    lastSendTime = millis();

    Database.get(aClient, "/Led_Durumu", processData, false, "get_led");

    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (!isnan(humidity) && !isnan(temperature)) {
      object_t payload, objTemp, objHum, objTsVal, objTs;
      JsonWriter writer;

      writer.create(objTemp, "Sicaklik", number_t(temperature, 1));
      writer.create(objHum, "Nem", number_t(humidity, 1));
      writer.create(objTsVal, ".sv", string_t("timestamp"));
      writer.create(objTs, "UpdatedAt", objTsVal);
      writer.join(payload, 3, objTemp, objHum, objTs);

      Database.set<object_t>(aClient, "/Ortam", payload, processData, "set_ortam");
      Serial.printf("Sent -> Temp: %.1f C, Humidity: %.1f %%\n", temperature, humidity);
    } else {
      Serial.println("DHT11 sensor read failed");
    }
  }
}
