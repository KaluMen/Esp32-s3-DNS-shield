// Imena domena dolaze sa mreze i ne smeju da pokvare JSON. Cist C++.
#pragma once

// out mora imati bar strlen(in) + 1 bajtova
inline void jsonSafe(const char *in, char *out) {
  for (; *in; in++, out++) {
    unsigned char c = *in;
    *out = (c < 32 || c > 126 || c == '"' || c == '\\') ? '?' : c;
  }
  *out = 0;
}
