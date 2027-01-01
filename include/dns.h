#pragma once
#include "stats.h"

extern Stats stats;
void dnsBegin();
void dnsLoop();
void statsCopy(Stats &out);  // bezbedno iz drugog zadatka
