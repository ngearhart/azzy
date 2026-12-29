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

Adafruit_seesaw ss;
int32_t encoder_position;
int32_t modifier;
bool isRotarySetup = false;

bool lastButtonState[8];
bool buttonState[8];
uint32_t lastDebounceTime[8];

bool setupRotary()
{
  Serial.println("Looking for rotary");
  if (!muxIsPeripheralReady(MuxI2CAddress::LEFT_ARM)) {
    Serial.println("FAIL - Left arm is not connected");
    return false;
  }
  muxSelect(MuxI2CAddress::LEFT_ARM);

  if (!ss.begin(SEESAW_ADDR))
  {
    Serial.println("Couldn't find rotary");
    return false;
  }
  Serial.println("rotary started");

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

bool isButtonPressed(uint8_t buttonPin) {
  uint32_t now = millis();

  bool reading = ss.digitalRead(buttonPin);
  // If the switch changed due to noise or pressing, reset the timer
  if (reading != lastButtonState[buttonPin]) {
    lastDebounceTime[buttonPin] = now;
  }

  // If the reading has stayed the same longer than the debounce delay, accept it
  if ((now - lastDebounceTime[buttonPin]) > DEBOUNCE_DELAY) {
    if (reading != buttonState[buttonPin]) {
      buttonState[buttonPin] = reading;

      if (!buttonState[buttonPin]) {  // Pullup - false => pressed
        return true;
      }
    }
  }

  lastButtonState[buttonPin] = reading;
  return false;
}

void readRotary()
{
  if (!muxIsPeripheralReady(MuxI2CAddress::LEFT_ARM)) {
    isRotarySetup = false;
    return;
  } else if (!isRotarySetup) {
    setupRotary();
  }
  muxSelect(MuxI2CAddress::LEFT_ARM);
  if (isButtonPressed(SS_SWITCH_UP))
  {
    Serial.println("UP pressed - Setting LED brightness to max");
    setLedBrightness(UINT8_MAX);
  }
  if (isButtonPressed(SS_SWITCH_DOWN))
  {
    Serial.println("DOWN pressed - Setting LED brightness to 0");
    setLedBrightness(0);
  }
  if (isButtonPressed(SS_SWITCH_SELECT))
  {
    if (isInfinitePulseRunning())
    {
      Serial.println("SELECT pressed - stopping infinite pulse");
      stopAnimation();
    }
    else
    {
      Serial.println("SELECT pressed - starting infinite pulse");
      startInfinitePulse();
    }
  }
  if (isButtonPressed(SS_SWITCH_LEFT))
  {
    Serial.println("LEFT pressed!");
    // playHapticEffect(HAPTIC_MEDIUM_CLICK_60);
  }
  if (isButtonPressed(SS_SWITCH_RIGHT))
  {
    Serial.println("RIGHT pressed!");
    // playHapticEffect(HAPTIC_MEDIUM_CLICK_60);
  }

  int32_t new_position = ss.getEncoderPosition();
  // did we move around?
  if (encoder_position != new_position)
  {
    int8_t delta = new_position - encoder_position;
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
