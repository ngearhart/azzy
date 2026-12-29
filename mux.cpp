#include "mux.h"
#include "constants.h"
#include "Wire.h"

enum MuxI2CAddress currentAddress = MuxI2CAddress::FLOWEY;
enum MuxI2CAddress prevAddress = MuxI2CAddress::FLOWEY;

/// @brief Change the I2C Multiplexer to select a specific port as described in MuxI2CAddress enum
/// @param  address The address to switch to
void muxSelect(enum MuxI2CAddress address) {
  if (address == currentAddress) return;
  if (address > 3) return;

  Wire.beginTransmission(PCAADDR);
  Wire.write(1 << address);
  Wire.endTransmission();
  prevAddress = currentAddress;
  currentAddress = address;
  delay(10); // Enhance stability - sometimes the I2C bus does not quite switch over when there is no delay, leading to malformed messages
}

/// @brief Read the READY pin on the I2C hot swap buffer to determine whether a peripheral is ready - NOT whether it is attached.
/// @param address Which address to use
/// @return True if the peripheral is attached
bool muxIsPeripheralReady(enum MuxI2CAddress muxAddress, uint8_t i2cAddress) {
  // See https://cdn-learn.adafruit.com/assets/assets/000/103/421/original/tca4307.pdf - HIGH = ready, LOW = not ready

  // PinStatus pinStatus = digitalRead((pin_size_t) address + I2C_HOTSWAP_READY_GPIO_OFFSET);
  // DEBUG_SERIAL.print("PERIPHERAL READY CHECK pin= ");
  // DEBUG_SERIAL.print((pin_size_t) address + I2C_HOTSWAP_READY_GPIO_OFFSET);
  // DEBUG_SERIAL.print(" isLow=");
  // DEBUG_SERIAL.print(pinStatus == PinStatus::LOW);
  // DEBUG_SERIAL.print(" isHigh=");
  // DEBUG_SERIAL.println(pinStatus == PinStatus::HIGH);
  muxSelect(muxAddress);
  if (muxAddress != MuxI2CAddress::CENTER && digitalRead((pin_size_t) muxAddress + I2C_HOTSWAP_READY_GPIO_OFFSET) == PinStatus::LOW) {
    return false;
  }

  // Ping the device
  Wire.beginTransmission(i2cAddress);
  return !Wire.endTransmission();
}

/// @brief Set up the I2C Hotswap READY pins
void muxSetup() {
  pinMode(I2C_HOTSWAP_READY_GPIO_OFFSET, PinMode::INPUT);
  pinMode(I2C_HOTSWAP_READY_GPIO_OFFSET + 1, PinMode::INPUT);
  pinMode(I2C_HOTSWAP_READY_GPIO_OFFSET + 2, PinMode::INPUT);
}
