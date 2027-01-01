#include <LittleFS.h>
#include <mutex>
#include "lists.h"
#include "rules.h"
#include "bighash.h"

// data/biglist.bin ugradjen u firmware (platformio.ini: board_build.embed_files)
extern const uint8_t bigStart[] asm("_binary_data_biglist_bin_start");
extern const uint8_t bigEnd[] asm("_binary_data_biglist_bin_end");

static Rules rules;
static std::mutex lock;  // menja samo web zadatak, cita i DNS

static void load(const char *path, std::set<std::string> &s) {
  File f = LittleFS.open(path, "r");
  while (f && f.available()) {
    String line = f.readStringUntil('\n');
    if (validDomain(line.c_str())) s.insert(line.c_str());
  }
}

static bool save(const char *path, const std::set<std::string> &s) {
  File f = LittleFS.open("/tmp", "w");
  if (!f) return false;
  for (auto &d : s)
    if (f.print((d + "\n").c_str()) != d.size() + 1) return false;
  f.close();
  return LittleFS.rename("/tmp", path);  // stari fajl ostaje ako upis pukne
}

void listsBegin() {
  rules.extra = [](const char *n) { return bigBlocked(n, bigStart, (bigEnd - bigStart) / 8); };
  Serial.printf("Velika lista: %u domena\n", (unsigned)((bigEnd - bigStart) / 8));
  if (!LittleFS.begin(true)) {  // prvi put formatira
    Serial.println("Liste: flash nije dostupan");
    return;
  }
  load("/block.txt", rules.block);
  load("/allow.txt", rules.allow);
}

bool listsBlocked(const char *name) {
  std::lock_guard<std::mutex> g(lock);
  return rules.blocked(name);
}

bool listsChange(const String &domain, const String &action) {
  if (!validDomain(domain.c_str())) return false;
  // shortcut: najvise 1000 pravila, cuvaju se u RAM-u.
  if (action != "remove" && rules.block.size() + rules.allow.size() >= 1000) return false;
  {
    std::lock_guard<std::mutex> g(lock);
    if (action == "block") rules.doBlock(domain.c_str());
    else if (action == "allow") rules.doAllow(domain.c_str());
    else if (action == "remove") rules.remove(domain.c_str());
    else return false;
  }
  bool a = save("/block.txt", rules.block), b = save("/allow.txt", rules.allow);
  return a && b;
}

static String array(const std::set<std::string> &s) {
  String j = "[";
  for (auto &d : s) {
    if (j.length() > 1) j += ',';
    j += '"';
    j += d.c_str();  // validDomain garantuje bezbedne znakove
    j += '"';
  }
  return j + "]";
}

String listsJson() {
  return "\"block\":" + array(rules.block) + ",\"allow\":" + array(rules.allow);
}
