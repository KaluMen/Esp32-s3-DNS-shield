#include <assert.h>
#include <stdio.h>
#include "../include/blocklist.h"

int main() {
  uint8_t m[128] = {0x12, 0x34, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0,
                    3, 'A', 'd', 's', 11, 'D','o','u','b','l','e','c','l','i','c','k',
                    3, 'n', 'e', 't', 0, 0, 1, 0, 1};
  const int len = 37;
  char name[256];
  assert(parseQuestion(m, len, name) == len);
  assert(!strcmp(name, "ads.doubleclick.net"));
  assert(!parseQuestion(m, len - 1, name));  // odsecen paket
  assert(!parseQuestion(m, 20, name));
  assert(isBlocked("doubleclick.net") && isBlocked("ads.doubleclick.net"));
  assert(!isBlocked("notdoubleclick.net") && !isBlocked("example.com"));
  assert(blockedReply(m, len) == len + 16 && m[7] == 1 && m[2] == 0x81);
  m[len - 3] = 28;
  assert(blockedReply(m, len) == len + 28);
  m[len - 3] = 65;  // HTTPS zapis
  assert(blockedReply(m, len) == len && m[7] == 0);
  puts("OK");
}
