// Parsiranje imena iz DNS upita, blocklist i odgovor za blokiran domen. Cist C++.
#pragma once
#include <stdint.h>
#include <string.h>

// shortcut: mala test lista u kodu i linearna pretraga; za hiljade domena
// prebaciti u fajl na flash-u i sortirane hash-eve u PSRAM.
static const char *const BLOCKLIST[] = {
    // reklame i pracenje
    "doubleclick.net",
    "googlesyndication.com",
    "googleadservices.com",
    "google-analytics.com",
    "adservice.google.com",
    "googletagservices.com",
    "adocean.pl",
    "gemius.pl",
    "adnxs.com",
    "criteo.com",
    "criteo.net",
    "taboola.com",
    "outbrain.com",
    "mgid.com",
    "rubiconproject.com",
    "pubmatic.com",
    "openx.net",
    "casalemedia.com",
    "amazon-adsystem.com",
    "adform.net",
    "smartadserver.com",
    "adsrvr.org",
    "3lift.com",
    "sharethrough.com",
    "teads.tv",
    "scorecardresearch.com",
    "hotjar.com",
    "analytics.tiktok.com",
    // kladionice (ceo sajt)
    "mozzartbet.com",
    "meridianbet.rs",
    "maxbet.rs",
    "soccerbet.rs",
    "balkanbet.rs",
    "superbet.rs",
    "bet365.rs",
    "1xbet.rs",
    "admiralbet.rs",
    "merkurxtip.rs",
    "oktagonbet.com",
    "volcanobet.rs",
    "brazilbet.rs",
    "starbet.rs",
    "betwinner.rs",
    "betole.com",
    "ambassadorbet.rs",
    "king.rs",
    "mrbit.rs",
    "tasbet.rs",
    "vivatbet.rs",
    "rizk.rs",
    "lutrija.rs",
};

// Upisuje ime malim slovima u name. Vraca kraj sekcije pitanja ili 0 ako paket nije ispravan.
inline int parseQuestion(const uint8_t *m, int len, char (&name)[256]) {
  if (len < 12 || m[4] != 0 || m[5] != 1) return 0;  // tacno jedno pitanje
  int i = 12, n = 0;
  while (i < len && m[i] != 0) {
    int label = m[i++];
    if (label > 63 || i + label > len || n + label + 1 > 254) return 0;
    if (n) name[n++] = '.';
    while (label--) {
      char c = m[i++];
      name[n++] = (c >= 'A' && c <= 'Z') ? c + 32 : c;
    }
  }
  name[n] = 0;
  return i + 5 <= len ? i + 5 : 0;  // nula, tip, klasa
}

// tacan domen ili bilo koji poddomen
inline bool isBlocked(const char *name) {
  size_t n = strlen(name);
  for (const char *d : BLOCKLIST) {
    size_t k = strlen(d);
    if (n >= k && !strcmp(name + n - k, d) && (n == k || name[n - k - 1] == '.'))
      return true;
  }
  return false;
}

// Pretvara upit u odgovor: A -> 0.0.0.0, AAAA -> ::, ostali tipovi prazan odgovor.
// m mora imati bar qend + 28 bajtova.
inline int blockedReply(uint8_t *m, int qend) {
  int type = (m[qend - 4] << 8) | m[qend - 3];
  int rdlen = type == 1 ? 4 : type == 28 ? 16 : 0;
  m[2] = 0x80 | (m[2] & 0x79);  // odgovor, zadrzi opcode i RD
  m[3] = 0x80;                  // RA, NOERROR
  memset(m + 6, 0, 6);          // brise i EDNS zapis iz upita
  if (!rdlen) return qend;
  m[7] = 1;
  const uint8_t rr[] = {0xC0, 0x0C, 0, (uint8_t)type, 0, 1, 0, 0, 0, 60, 0, (uint8_t)rdlen};
  memcpy(m + qend, rr, sizeof(rr));
  memset(m + qend + sizeof(rr), 0, rdlen);
  return qend + sizeof(rr) + rdlen;
}
