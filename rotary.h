#ifndef __ROTARY_H__
#define __ROTARY_H__

#include "Adafruit_seesaw.h"

#define SS_SWITCH_SELECT 1
#define SS_SWITCH_UP     2
#define SS_SWITCH_LEFT   3
#define SS_SWITCH_DOWN   4
#define SS_SWITCH_RIGHT  5

#define SEESAW_ADDR      0x49

#define DEBOUNCE_DELAY 40

bool setupRotary();
void readRotary();

#endif
