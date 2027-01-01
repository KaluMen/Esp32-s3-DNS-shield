#include <Arduino.h>
#include <WiFi.h>
#include "dns.h"
#include "web.h"
#include "lists.h"
#include "secrets.h"

void setup() {
  Serial.begin(115200);
  Serial.setTxTimeoutMs(0);  // za ESP32-S3 da ne blokira Serial Monitor
  delay(2000);  // vreme da se Serial Monitor poveze

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);  // bez Wi-Fi sleep-a DNS odgovara brze
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  listsBegin();
  dnsBegin();
  webBegin();
}

void loop() {
  dnsLoop();

  static uint32_t lastPrint = 0;
  if (millis() - lastPrint >= 30000) {
    lastPrint = millis();
    if (WiFi.status() == WL_CONNECTED)
      Serial.printf("IP: %s | RSSI: %d dBm\n",
                    WiFi.localIP().toString().c_str(), WiFi.RSSI());
    else
      Serial.printf("Nije povezan (status %d)\n", (int)WiFi.status());
    Serial.printf("Upiti: %lu | blokirani: %lu | prosledjeni: %lu\n",
                  (unsigned long)stats.total, (unsigned long)stats.blocked,
                  (unsigned long)stats.forwarded);
    Serial.printf("Slobodan RAM: %u B\n", (unsigned)ESP.getFreeHeap());
  }
  delay(1);
}
