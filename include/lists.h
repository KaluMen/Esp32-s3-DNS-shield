#pragma once
#include <Arduino.h>

void listsBegin();
bool listsBlocked(const char *name);
bool listsChange(const String &domain, const String &action);  // block, allow, remove
String listsJson();  // samo iz web zadatka
