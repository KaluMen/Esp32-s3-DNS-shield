#include <assert.h>
#include "../include/rules.h"

int main() {
  Rules r;
  r.doAllow("doubleclick.net");
  assert(!r.blocked("ads.doubleclick.net"));
  r.doBlock("ads.doubleclick.net");  // precizniji pobedjuje
  assert(r.blocked("x.ads.doubleclick.net") && !r.blocked("doubleclick.net"));
  r.doBlock("example.com");
  assert(r.blocked("www.example.com"));
  r.doAllow("example.com");
  assert(!r.blocked("example.com") && !r.block.count("example.com"));
  assert(validDomain("a-b.rs") && !validDomain("a b.rs") && !validDomain("rs"));
}
