// Korisnicke liste preko ugradjene. Najprecizniji domen pobedjuje. Cist C++.
#pragma once
#include <set>
#include <string>
#include "blocklist.h"

struct Rules {
  std::set<std::string> block, allow;
  bool (*extra)(const char *) = nullptr;  // velika lista

  bool blocked(const char *name) const {
    for (const char *p = name; p; p = strchr(p, '.'), p = p ? p + 1 : p) {
      if (allow.count(p)) return false;
      if (block.count(p)) return true;
    }
    return isBlocked(name) || (extra && extra(name));
  }
  void doBlock(const std::string &d) {
    allow.erase(d);
    if (!blocked(d.c_str())) block.insert(d);
  }
  void doAllow(const std::string &d) {
    block.erase(d);
    if (blocked(d.c_str())) allow.insert(d);
  }
  void remove(const std::string &d) { block.erase(d); allow.erase(d); }
};

inline bool validDomain(const char *d) {
  size_t n = strlen(d);
  return n > 2 && n < 254 && strchr(d, '.') && d[0] != '.' && d[n - 1] != '.' &&
         strspn(d, "abcdefghijklmnopqrstuvwxyz0123456789.-_") == n;
}
