// Tabela upita koji cekaju odgovor od upstream servera. Cist C++, testira se na PC-u.
#pragma once
#include <stdint.h>

// shortcut: fiksno 32 upita u letu, povecati ako se u logu pojavi "tabela puna".
constexpr int PENDING_MAX = 32;
constexpr uint32_t PENDING_TIMEOUT_MS = 3000;

struct Pending {
  bool used;
  uint16_t upId, clientId, clientPort;
  uint32_t clientIp, started;
};

inline bool alive(const Pending &p, uint32_t now) {
  return p.used && now - p.started < PENDING_TIMEOUT_MS;
}

// false ako je tabela puna ili je upId vec zauzet
inline bool pendingAdd(Pending *t, const Pending &n) {
  Pending *slot = nullptr;
  for (int i = 0; i < PENDING_MAX; i++) {
    if (!alive(t[i], n.started)) slot = &t[i];
    else if (t[i].upId == n.upId) return false;
  }
  if (!slot) return false;
  *slot = n;
  slot->used = true;
  return true;
}

// nadje upit i oslobodi mesto
inline bool pendingTake(Pending *t, uint16_t upId, uint32_t now, Pending &out) {
  for (int i = 0; i < PENDING_MAX; i++) {
    if (alive(t[i], now) && t[i].upId == upId) {
      out = t[i];
      t[i].used = false;
      return true;
    }
  }
  return false;
}
