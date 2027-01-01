// prvo: python3 tools/make_list.py
#include <assert.h>
#include <stdio.h>
#include "../include/bighash.h"

int main() {
  static uint8_t d[4 << 20];
  FILE *f = fopen("data/biglist.bin", "rb");
  assert(f);
  size_t n = fread(d, 1, sizeof(d), f) / 8;
  assert(n > 100000);
  assert(bigBlocked("mozzartbet.com", d, n) && bigBlocked("www.mozzartbet.com", d, n));
  assert(!bigBlocked("google.com", d, n) && !bigBlocked("connectivitycheck.gstatic.com", d, n));
  puts("OK");
}
