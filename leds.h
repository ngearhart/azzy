#ifndef __LEDS_H__
#define __LEDS_H__

#include <Adafruit_NeoPXL8.h>

// Smaller speed factor = faster pulses
#define SPEED_FACTOR 4
#define PULSE_LENGTH 256
#define NUM_LEDS_PER_STRIP 90

enum LedPosition {
    LED_LEFT_ARM,
    LED_RIGHT_ARM,
    LED_LEFT_SIDE,
    LED_RIGHT_SIDE
};

enum LedAnimationType {
    COLOR_PULSE,
    ERROR_PULSE
};

void ledLoop1();
bool setupLeds();
void setLedBrightness(uint8_t brightness);
bool modifyLedBrightness(int16_t change);
void pulseLeds(enum LedPosition position);
void updateLeds();

void startInfinitePulse();
void stopAnimation();
bool isInfinitePulseRunning();
void pulseLedsLeftArm();
void pulseLedsRightArm();
void pulseLedsLeftSide();
void pulseLedsRightSide();
void pulseAllLeds();
void setLedAnimation(enum LedAnimationType animation);

#endif
