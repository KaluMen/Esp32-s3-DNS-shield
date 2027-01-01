#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "dns.h"
#include "web.h"
#include "json.h"
#include "dashboard.h"
#include "secrets.h"
#include "lists.h"
#include "add_page.h"
#include <set>

static WebServer http(80);

// Digest: lozinka se ne salje preko mreze u citljivom obliku.
static bool allowed() {
  if (http.authenticate(WEB_USER, WEB_PASSWORD)) return true;
  http.requestAuthentication(DIGEST_AUTH);
  return false;
}

static void sendStats() {
  if (!allowed()) return;
  static Stats s;  // kopija, da DNS ne ceka dok se pravi JSON
  statsCopy(s);
  String j;
  j.reserve(24000);
  char head[200];
  snprintf(head, sizeof(head),
           "{\"ip\":\"%s\",\"rssi\":%d,\"uptime\":%lu,\"total\":%lu,\"blocked\":%lu,"
           "\"forwarded\":%lu,\"events\":[",
           WiFi.localIP().toString().c_str(), (int)WiFi.RSSI(),
           (unsigned long)(esp_timer_get_time() / 1000000), (unsigned long)s.total,
           (unsigned long)s.blocked, (unsigned long)s.forwarded);
  j += head;
  for (int i = 0; i < s.count(); i++) {
    const Event &e = s.recent(i);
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

static void sendDomains() {
  if (!allowed()) return;
  static Stats s;
  statsCopy(s);
  std::set<String> names;
  for (int i = 0; i < s.count(); i++) {
    const char *n = s.recent(i).name;
    if (strlen(n) < sizeof(s.events[0].name) - 1) names.insert(n);  // preskoci skracena
  }
  String j = "{\"domains\":[";
  bool first = true;
  for (auto &n : names) {
    char safe[64];
    jsonSafe(n.c_str(), safe);
    j += first ? "{\"n\":\"" : ",{\"n\":\"";
    j += safe;
    j += listsBlocked(n.c_str()) ? "\",\"b\":true}" : "\",\"b\":false}";
    first = false;
  }
  j += "]," + listsJson() + "}";
  http.send(200, "application/json", j);
}

// Zaglavlje X-Shield tudji sajt ne moze da posalje umesto tebe.
static void changeRule() {
  if (!allowed()) return;
  bool ok = http.hasHeader("X-Shield") && listsChange(http.arg("name"), http.arg("action"));
  http.send(ok ? 200 : 400, "text/plain", ok ? "ok" : "greska");
}

static void webTask(void *) {
  for (;;) {
    http.handleClient();
    delay(2);
  }
}

void webBegin() {
  http.on("/", [] {
    if (allowed()) http.send_P(200, "text/html; charset=utf-8", DASHBOARD);
  });
  http.on("/api/stats", sendStats);
  http.on("/add", [] {
    if (allowed()) http.send_P(200, "text/html; charset=utf-8", ADD_PAGE);
  });
  http.on("/api/domains", sendDomains);
  http.on("/api/rule", HTTP_POST, changeRule);
  static const char *headers[] = {"X-Shield"};
  http.collectHeaders(headers, 1);
  http.begin();
  // Arduino loop (DNS) radi na jezgru 1, web na jezgru 0.
  xTaskCreatePinnedToCore(webTask, "web", 8192, nullptr, 1, nullptr, 0);
}
