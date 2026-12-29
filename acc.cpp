
#include "acc.h"
#include "mux.h"
#include "constants.h"
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_LIS3DH.h>
#include <Adafruit_Sensor.h>

sensors_event_t prevEvent[4];

// Corresponds to MuxI2CAddress
Adafruit_LIS3DH imuSensor[4] = {Adafruit_LIS3DH(), Adafruit_LIS3DH(), Adafruit_LIS3DH(), Adafruit_LIS3DH()};
bool imuSensorIsSetup[4] = {false, false, false, false};

enum MuxI2CAddress sensorAddresses[3] = {MuxI2CAddress::CENTER, MuxI2CAddress::LEFT_ARM, MuxI2CAddress::RIGHT_ARM};

bool setupAccelerometer(enum MuxI2CAddress address)
{
  #ifdef DEBUG_SERIAL
  DEBUG_SERIAL.print("Starting IMU at ");
  DEBUG_SERIAL.println(address);
  #endif
  if (!muxIsPeripheralReady(address, IMU_I2C_ADDRESS)) {
    #ifdef DEBUG_SERIAL
    DEBUG_SERIAL.println("FAIL - Peripheral is not connected");
    #endif
    return false;
  }
  bool started = false;
  for (uint8_t i = 0; i < 10; i++)
  {
    if (imuSensor[address].begin(IMU_I2C_ADDRESS))
    {
      started = true;
      break;
    }
    else
    { // change this to 0x19 for alternative i2c address
      
  #ifdef DEBUG_SERIAL
      DEBUG_SERIAL.print("Couldnt start IMU (trying again) at ");
      DEBUG_SERIAL.println(address);
  #endif
      delay(100);
    }
  }
  if (!started)
  {
    return false;
  }
  
#ifdef DEBUG_SERIAL
  DEBUG_SERIAL.print("LIS3DH IMU initialized at ");
  DEBUG_SERIAL.println(address);
#endif

  imuSensor[address].setPerformanceMode(LIS3DH_MODE_LOW_POWER);
  imuSensor[address].setDataRate(LIS3DH_DATARATE_10_HZ);
  imuSensorIsSetup[address] = true;
  return true;
}

bool setupAccelerometers()
{
  for (enum MuxI2CAddress addr : sensorAddresses)
  {
    if (!setupAccelerometer(addr))
    {
      return false;
    }
  }
  return true;
}

void readAccelerometers(enum MuxI2CAddress address, int delayMs, void (*callback)(void))
{
  if (!muxIsPeripheralReady(address, IMU_I2C_ADDRESS))
  {
    imuSensorIsSetup[address] = false;
    return;
  }
  else if (!imuSensorIsSetup[address])
  {
    setupAccelerometer(address);
  }

  sensors_event_t event;
  imuSensor[address].getEvent(&event);

  int dx = 0;
  int dy = 0;
  int dz = 0;

  if (prevEvent[address].acceleration.x != 0)
  {
    dx = floor(abs(prevEvent[address].acceleration.x - event.acceleration.x) / delayMs * 1000);
    dy = floor(abs(prevEvent[address].acceleration.y - event.acceleration.y) / delayMs * 1000);
    dz = floor(abs(prevEvent[address].acceleration.z - event.acceleration.z) / delayMs * 1000);
  }
  prevEvent[address] = event;

  if (dx > ACC_TRIGGER_THRESHOLD || dy > ACC_TRIGGER_THRESHOLD || dz > ACC_TRIGGER_THRESHOLD)
  {
  #ifdef DEBUG_SERIAL
    DEBUG_SERIAL.print("Acc event addr=");
    DEBUG_SERIAL.print(address);
    DEBUG_SERIAL.print(" dx=");
    DEBUG_SERIAL.print(dx);
    DEBUG_SERIAL.print(" dy=");
    DEBUG_SERIAL.print(dy);
    DEBUG_SERIAL.print(" dz=");
    DEBUG_SERIAL.println(dz);
  #endif
    callback();
  }
}