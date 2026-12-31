#include <Arduino.h>
#include <WiFi.h>
#include "secrets.h"

void setup() {
  Serial.begin(115200);
  delay(2000);  // vreme da se Serial Monitor poveze

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  static uint32_t lastPrint = 0;
  if (millis() - lastPrint < 5000) return;
  lastPrint = millis();

  Serial.printf("MAC: %s | Flash: %u MB | PSRAM: %u KB\n",
                WiFi.macAddress().c_str(),
                (unsigned)(ESP.getFlashChipSize() / (1024 * 1024)),
                (unsigned)(ESP.getPsramSize() / 1024));

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("Povezan | IP: %s | RSSI: %d dBm\n",
                  WiFi.localIP().toString().c_str(), WiFi.RSSI());
  } else {
    Serial.printf("Nije povezan (status %d)\n", (int)WiFi.status());
  }
}
