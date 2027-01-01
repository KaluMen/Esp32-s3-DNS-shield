// Brojaci i poslednji dogadjaji, samo u RAM-u (brisu se na restart). Cist C++.
#pragma once
#include <stdint.h>
#include <stdio.h>

constexpr int EVENTS_MAX = 200;

struct Event {
  uint32_t ms, ip;
  bool blocked;
  char name[64];  // duza imena se skracuju
};

struct Stats {
  uint32_t total, blocked, forwarded;
  Event events[EVENTS_MAX];  // kruzni bafer, novi prepisuje najstariji

  void add(uint32_t ms, uint32_t ip, const char *name, bool isBlocked) {
    Event &e = events[total % EVENTS_MAX];
    e.ms = ms;
    e.ip = ip;
    e.blocked = isBlocked;
    snprintf(e.name, sizeof(e.name), "%s", name);
    total++;
    if (isBlocked) blocked++;
  }

  int count() const { return total < EVENTS_MAX ? total : EVENTS_MAX; }
  // 0 je najnoviji; vazi za i < count()
  const Event &recent(int i) const { return events[(total - 1 - i) % EVENTS_MAX]; }
};
