// Pretraga velike liste: sortirani 64-bitni FNV-1a hesevi (tools/make_list.py). Cist C++.
#pragma once
#include <stdint.h>
#include <string.h>

inline uint64_t fnv1a(const char *s) {
  uint64_t h = 0xcbf29ce484222325ULL;
  while (*s) h = (h ^ (uint8_t)*s++) * 0x100000001b3ULL;
  return h;
}

// provera domena i svih nadredjenih domena
inline bool bigBlocked(const char *name, const uint8_t *data, size_t count) {
  for (const char *p = name; p && strchr(p, '.'); p = strchr(p, '.') + 1) {
    uint64_t want = fnv1a(p), got;
    size_t lo = 0, hi = count;
    while (lo < hi) {
      size_t mid = (lo + hi) / 2;
      memcpy(&got, data + mid * 8, 8);
      if (got == want) return true;
      if (got < want) lo = mid + 1;
      else hi = mid;
    }
  }
  return false;
}
