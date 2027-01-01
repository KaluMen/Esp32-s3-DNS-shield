#include <assert.h>
#include <string.h>
#include "../include/json.h"

int main() {
  char out[16];
  jsonSafe("a\"b\\c\n.rs", out);
  assert(!strcmp(out, "a?b?c?.rs"));
}
