#ifndef __CONSTANTS_H__
#define __CONSTANTS_H__


// Feather RP2040 SCORPIO pinout
// Default pins =  {16, 17, 18, 19, 20, 21, 22, 23};

#define LEFT_ARM_LED_PIN 16
#define RIGHT_ARM_LED_PIN 17
#define LEFT_SIDE_LED_PIN 18
#define RIGHT_SIDE_LED_PIN 19

// 20 seems maybe good - needs tuning
#define ACC_TRIGGER_THRESHOLD 40

#define I2C_CLOCK_SPEED 10000

#define DEBUG_SERIAL Serial

#endif
