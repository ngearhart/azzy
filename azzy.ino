#include "acc.h"
#include "leds.h"
#include "mux.h"
#include "rotary.h"
#include "haptic.h"
#include "constants.h"

bool attemptSetupProcedure()
{
  bool accIsSetup = setupAccelerometers();
  bool rotaryIsSetup = setupRotary();
  bool hapticIsSetup = setupHaptic();
  return accIsSetup && rotaryIsSetup && hapticIsSetup;
}

void setup(void)
{
#ifdef DEBUG_SERIAL
  DEBUG_SERIAL.begin(9600);
  DEBUG_SERIAL.println("Setup starting");
#endif

  setupLeds();
  muxSetup();

  modifyLedBrightness(INT8_MAX);
  pulseAllLeds();
  for (uint16_t i = 0; i < PULSE_LENGTH; i++)
  {
    updateLeds();
    delay(10);
  }

  while (!attemptSetupProcedure())
  {
    setLedAnimation(LedAnimationType::ERROR_PULSE);
    pulseAllLeds();
    for (uint16_t i = 0; i < PULSE_LENGTH; i++)
    {
      updateLeds();
      delay(10);
    }
    delay(500);
  }
  setLedAnimation(LedAnimationType::COLOR_PULSE);

  #ifdef DEBUG_SERIAL
  DEBUG_SERIAL.println("Setup complete");
  #endif
}

void loop1()
{
  ledLoop1();
}

int delayMs = 10;
uint8_t sleepCounter = 0;
void loop()
{
  if (sleepCounter == 0)
  {
    readAccelerometers(MuxI2CAddress::LEFT_ARM, delayMs * 10, pulseLedsLeftArm);
    readAccelerometers(MuxI2CAddress::RIGHT_ARM, delayMs * 10, pulseLedsRightArm);
    readAccelerometers(MuxI2CAddress::CENTER, delayMs * 10, pulseAllLeds);
  }

  if (sleepCounter % 5 == 0)
  {
    readRotary(); // Read rotary twice as often as ACCs
  }

  sleepCounter++;
  sleepCounter %= 10;
  updateLeds();
  delay(delayMs);
}
