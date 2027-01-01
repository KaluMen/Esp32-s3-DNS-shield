#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "dns.h"
#include "web.h"
#include "json.h"
#include "dashboard.h"

static WebServer http(80);

static void sendStats() {
  String j;
  j.reserve(8000);
  char head[200];
  snprintf(head, sizeof(head),
           "{\"ip\":\"%s\",\"rssi\":%d,\"uptime\":%lu,\"total\":%lu,\"blocked\":%lu,"
           "\"forwarded\":%lu,\"events\":[",
           WiFi.localIP().toString().c_str(), (int)WiFi.RSSI(),
           (unsigned long)(esp_timer_get_time() / 1000000), (unsigned long)stats.total,
           (unsigned long)stats.blocked, (unsigned long)stats.forwarded);
  j += head;
  for (int i = 0; i < stats.count(); i++) {
    const Event &e = stats.recent(i);
    char name[sizeof(e.name)], row[160];
    jsonSafe(e.name, name);
    snprintf(row, sizeof(row), "%s{\"ago\":%lu,\"ip\":\"%s\",\"name\":\"%s\",\"blocked\":%s}",
             i ? "," : "", (unsigned long)((millis() - e.ms) / 1000),
             IPAddress(e.ip).toString().c_str(), name, e.blocked ? "true" : "false");
    j += row;
  }
  j += "]}";
  http.sendHeader("Cache-Control", "no-store");
  http.send(200, "application/json", j);
}

// shortcut: bez lozinke jer stranica samo cita; dodati pre izmene blockliste.
void webBegin() {
  http.on("/", [] { http.send_P(200, "text/html; charset=utf-8", DASHBOARD); });
  http.on("/api/stats", sendStats);
  http.begin();
}

void webLoop() { http.handleClient(); }
