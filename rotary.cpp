/*
 * This example shows how to read from a seesaw encoder module.
 * The available encoder API is:
 *      int32_t getEncoderPosition();
        int32_t getEncoderDelta();
        void enableEncoderInterrupt();
        void disableEncoderInterrupt();
 */
#include "rotary.h"
#include "leds.h"
#include "mux.h"
#include "haptic.h"
#include "constants.h"

Adafruit_seesaw ss;
int32_t encoder_position;
int32_t modifier;
bool isRotarySetup = false;

bool lastButtonState[8];
bool buttonState[8];
uint32_t lastDebounceTime[8];

bool setupRotary()
{

#ifdef DEBUG_SERIAL
  DEBUG_SERIAL.println("Looking for rotary");
#endif
  if (!muxIsPeripheralReady(MuxI2CAddress::LEFT_ARM, SEESAW_ADDR))
  {
#ifdef DEBUG_SERIAL
    DEBUG_SERIAL.println("FAIL - Left arm is not connected");
#endif
    return false;
  }

  if (!ss.begin(SEESAW_ADDR))
  {

#ifdef DEBUG_SERIAL
    DEBUG_SERIAL.println("Couldn't find rotary");
#endif
    return false;
  }

#ifdef DEBUG_SERIAL
  DEBUG_SERIAL.println("rotary started");
#endif

  ss.pinMode(SS_SWITCH_UP, INPUT_PULLUP);
  ss.pinMode(SS_SWITCH_DOWN, INPUT_PULLUP);
  ss.pinMode(SS_SWITCH_LEFT, INPUT_PULLUP);
  ss.pinMode(SS_SWITCH_RIGHT, INPUT_PULLUP);
  ss.pinMode(SS_SWITCH_SELECT, INPUT_PULLUP);

  // get starting position
  encoder_position = ss.getEncoderPosition();

  isRotarySetup = true;
  return true;
}

bool isButtonPressed(uint8_t buttonPin)
{
  uint32_t now = millis();

  bool reading = ss.digitalRead(buttonPin);
  // If the switch changed due to noise or pressing, reset the timer
  if (reading != lastButtonState[buttonPin])
  {
    lastDebounceTime[buttonPin] = now;
  }

  // If the reading has stayed the same longer than the debounce delay, accept it
  if ((now - lastDebounceTime[buttonPin]) > DEBOUNCE_DELAY)
  {
    if (reading != buttonState[buttonPin])
    {
      buttonState[buttonPin] = reading;

      if (!buttonState[buttonPin])
      { // Pullup - false => pressed
        return true;
      }
    }
  }

  lastButtonState[buttonPin] = reading;
  return false;
}

void readRotary()
{
  if (!muxIsPeripheralReady(MuxI2CAddress::LEFT_ARM, SEESAW_ADDR))
  {
    isRotarySetup = false;
    return;
  }
  else if (!isRotarySetup)
  {
    setupRotary();
    delay(10);
  }
  if (isButtonPressed(SS_SWITCH_UP))
  {

#ifdef DEBUG_SERIAL
    DEBUG_SERIAL.println("UP pressed - Setting LED brightness to max");
#endif
    setLedBrightness(UINT8_MAX);
  }
  if (isButtonPressed(SS_SWITCH_DOWN))
  {

#ifdef DEBUG_SERIAL
    DEBUG_SERIAL.println("DOWN pressed - Setting LED brightness to 0");
#endif
    setLedBrightness(0);
  }
  if (isButtonPressed(SS_SWITCH_SELECT))
  {
    if (isInfinitePulseRunning())
    {

#ifdef DEBUG_SERIAL
      DEBUG_SERIAL.println("SELECT pressed - stopping infinite pulse");
#endif
      stopAnimation();
    }
    else
    {

#ifdef DEBUG_SERIAL
      DEBUG_SERIAL.println("SELECT pressed - starting infinite pulse");
#endif
      startInfinitePulse();
    }
  }
  if (isButtonPressed(SS_SWITCH_LEFT))
  {

#ifdef DEBUG_SERIAL
    DEBUG_SERIAL.println("LEFT pressed!");
#endif
    // playHapticEffect(HAPTIC_MEDIUM_CLICK_60);
  }
  if (isButtonPressed(SS_SWITCH_RIGHT))
  {

#ifdef DEBUG_SERIAL
    DEBUG_SERIAL.println("RIGHT pressed!");
#endif
    // playHapticEffect(HAPTIC_MEDIUM_CLICK_60);
  }

  int32_t new_position = ss.getEncoderPosition();
  if (new_position == 0x01000000) // I2C issue
  {
    
    #ifdef DEBUG_SERIAL
    DEBUG_SERIAL.println("Rotary - detected bad i2c message");
    #endif
    return;
  }
  // did we move around?
  if (encoder_position != new_position)
  {
    int32_t delta = new_position - encoder_position;

    #ifdef DEBUG_SERIAL
    DEBUG_SERIAL.print("Rotary rotated - old=");
    DEBUG_SERIAL.print(encoder_position);
    DEBUG_SERIAL.print(" new=");
    DEBUG_SERIAL.print(new_position);
    DEBUG_SERIAL.print(" delta=");
    DEBUG_SERIAL.println(delta);
    #endif
  
    encoder_position = new_position; // and save for next round
    
    if (modifyLedBrightness(delta * 4))
    {
      playHapticEffect(HAPTIC_MEDIUM_CLICK_60);
    }
    else
    {
      // Too bright or too dim
      playHapticEffect(HAPTIC_SHORT_DOUBLE_CLICK_STRONG);
    }
  }
}
