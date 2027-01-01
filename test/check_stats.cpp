#include <assert.h>
#include <string.h>
#include "../include/stats.h"

int main() {
  static Stats s;
  assert(s.count() == 0);
  s.add(1, 2, "a.com", true);
  s.add(2, 2, "b.com", false);
  assert(s.total == 2 && s.blocked == 1 && !strcmp(s.recent(0).name, "b.com"));
  char longName[200] = {};
  memset(longName, 'x', 199);
  for (int i = 0; i < EVENTS_MAX; i++) s.add(i, 0, longName, false);
  assert(s.count() == EVENTS_MAX && strlen(s.recent(0).name) == 63);
  assert(s.recent(EVENTS_MAX - 1).ms == 0);  // a.com i b.com su istisnuti
  puts("OK");
}
