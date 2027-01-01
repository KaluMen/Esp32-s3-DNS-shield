#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <mutex>
#include "blocklist.h"
#include "lists.h"
#include "dns.h"
#include "pending.h"

Stats stats;
static std::mutex statsLock;  // pise DNS petlja, cita web zadatak

void statsCopy(Stats &out) {
  std::lock_guard<std::mutex> lock(statsLock);
  out = stats;
}

static const IPAddress UPSTREAM(1, 1, 1, 1);
static WiFiUDP server, upstream;
static Pending table[PENDING_MAX];
// shortcut: paketi preko 1460 B se seku (limit WiFiUDP), TCP DNS nije podrzan.
static uint8_t buf[1460];

static uint16_t getId() { return (buf[0] << 8) | buf[1]; }
static void setId(uint16_t id) { buf[0] = id >> 8; buf[1] = id & 0xFF; }

// Vraca duzinu paketa ili 0. Zaglavlje DNS poruke ima 12 bajtova.
static int receive(WiFiUDP &udp, bool wantResponse) {
  if (udp.parsePacket() <= 0) return 0;
  int len = udp.read(buf, sizeof(buf));
  if (len < 12 || ((buf[2] & 0x80) != 0) != wantResponse) return 0;
  return len;
}

static void send(WiFiUDP &udp, IPAddress ip, uint16_t port, int len) {
  if (!udp.beginPacket(ip, port)) return;
  udp.write(buf, len);
  if (!udp.endPacket()) Serial.println("DNS: slanje nije uspelo");
}

void dnsBegin() {
  if (!server.begin(53) || !upstream.begin(40053))
    Serial.println("DNS: ne mogu da otvorim UDP port");
}

void dnsLoop() {
  if (int len = receive(server, false)) {
    char name[256];
    int qend = parseQuestion(buf, len, name);
    bool blocked = qend && listsBlocked(name);
    {
      std::lock_guard<std::mutex> lock(statsLock);
      stats.add(millis(), (uint32_t)server.remoteIP(), qend ? name : "?", blocked);
    }
    Serial.printf("%s %s od %s\n", blocked ? "BLOK" : "OK  ", qend ? name : "?",
                  server.remoteIP().toString().c_str());
    if (blocked) {
      send(server, server.remoteIP(), server.remotePort(), blockedReply(buf, qend));
    } else {
      Pending p = {true, (uint16_t)esp_random(), getId(), server.remotePort(),
                   (uint32_t)server.remoteIP(), millis()};
      if (pendingAdd(table, p)) {
        setId(p.upId);
        send(upstream, UPSTREAM, 53, len);
        std::lock_guard<std::mutex> lock(statsLock);
        stats.forwarded++;
      } else {
        Serial.println("DNS: tabela puna ili dupli ID, upit odbacen");
      }
    }
  }

  if (int len = receive(upstream, true)) {
    Pending p;
    if (upstream.remoteIP() == UPSTREAM && upstream.remotePort() == 53 &&
        pendingTake(table, getId(), millis(), p)) {
      setId(p.clientId);
      send(server, IPAddress(p.clientIp), p.clientPort, len);
    }
  }
}
