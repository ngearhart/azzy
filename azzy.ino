#include "acc.h"
#include "leds.h"
#include "mux.h"
#include "rotary.h"
#include "haptic.h"

bool attemptSetupProcedure() {
  bool accIsSetup = setupAccelerometers();
  bool rotaryIsSetup = setupRotary();
  bool hapticIsSetup = setupHaptic();
  return accIsSetup && rotaryIsSetup && hapticIsSetup;
}

void setup(void) {
  Serial.begin(9600);
  Serial.println("Setup starting");
  setupLeds();

  modifyLedBrightness(INT8_MAX);
  pulseAllLeds();
  // startLedTest();
  for (uint16_t i = 0; i < PULSE_LENGTH; i++) {
    updateLeds();
    delay(10);
  }
  
  while (!attemptSetupProcedure()) {
    setLedAnimation(LedAnimationType::ERROR_PULSE);
    pulseAllLeds();
    for (uint16_t i = 0; i < PULSE_LENGTH; i++) {
      updateLeds();
      delay(10);
    }
    delay(500);
  }

  Serial.println("Setup complete");
}

void loop1() {
  ledLoop1();
}

int delayMs = 10;
uint8_t sleepCounter = 0;
void loop() {
  if (sleepCounter == 0) {
    readAccelerometers(MuxI2CAddress::LEFT_ARM, delayMs * 20, pulseLedsLeftArm);
    readAccelerometers(MuxI2CAddress::RIGHT_ARM, delayMs * 20, pulseLedsRightArm);
    readAccelerometers(MuxI2CAddress::CENTER, delayMs * 20, pulseAllLeds);
    readRotary();
  }

  sleepCounter++;
  sleepCounter %= 20;
  updateLeds();
  delay(delayMs);
}
