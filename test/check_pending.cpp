#include <assert.h>
#include <stdio.h>
#include "../include/pending.h"

int main() {
  Pending t[PENDING_MAX] = {}, out;
  assert(pendingAdd(t, {true, 7, 100, 5000, 1, 0}));
  assert(!pendingAdd(t, {true, 7, 101, 5001, 2, 1}));    // dupli ID
  assert(pendingTake(t, 7, 10, out) && out.clientId == 100);
  assert(!pendingTake(t, 7, 10, out));                   // vec preuzet
  for (int i = 0; i < PENDING_MAX; i++) assert(pendingAdd(t, {true, (uint16_t)i, 0, 0, 0, 20}));
  assert(!pendingAdd(t, {true, 999, 0, 0, 0, 21}));      // puna
  assert(!pendingTake(t, 1, 20 + PENDING_TIMEOUT_MS, out));       // istekao
  assert(pendingAdd(t, {true, 999, 0, 0, 0, 20 + PENDING_TIMEOUT_MS}));
  puts("OK");
}
