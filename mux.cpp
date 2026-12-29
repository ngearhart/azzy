#include "mux.h"
#include "Wire.h"

enum MuxI2CAddress currentAddress = MuxI2CAddress::FLOWEY;
enum MuxI2CAddress prevAddress = MuxI2CAddress::FLOWEY;

/// @brief Change the I2C Multiplexer to select a specific port as described in MuxI2CAddress enum
/// @param  address The address to switch to
void muxSelect(enum MuxI2CAddress address) {
  if (address == currentAddress) return;
  if (address > 3) return;
 
  Wire.setClock(10000);  // Low speed mode

  Wire.beginTransmission(PCAADDR);
  Wire.write(1 << address);
  Wire.endTransmission();
  prevAddress = currentAddress;
  currentAddress = address;
}

/// @brief Read the READY pin on the I2C hot swap buffer to determine whether a peripheral is ready - NOT whether it is attached.
/// @param address Which address to use
/// @return True if the peripheral is attached
bool muxIsPeripheralReady(enum MuxI2CAddress address) {
  // See https://cdn-learn.adafruit.com/assets/assets/000/103/421/original/tca4307.pdf - HIGH = ready, LOW = not ready

  // PinStatus pinStatus = digitalRead((pin_size_t) address + I2C_HOTSWAP_READY_GPIO_OFFSET);
  // Serial.print("PERIPHERAL READY CHECK pin= ");
  // Serial.print((pin_size_t) address + I2C_HOTSWAP_READY_GPIO_OFFSET);
  // Serial.print(" isLow=");
  // Serial.print(pinStatus == PinStatus::LOW);
  // Serial.print(" isHigh=");
  // Serial.println(pinStatus == PinStatus::HIGH);

  return address == MuxI2CAddress::CENTER || digitalRead((pin_size_t) address + I2C_HOTSWAP_READY_GPIO_OFFSET) == PinStatus::HIGH;
}

/// @brief Set up the I2C Hotswap READY pins
void muxSetup() {
  pinMode(I2C_HOTSWAP_READY_GPIO_OFFSET, PinMode::INPUT);
  pinMode(I2C_HOTSWAP_READY_GPIO_OFFSET + 1, PinMode::INPUT);
  pinMode(I2C_HOTSWAP_READY_GPIO_OFFSET + 2, PinMode::INPUT);
}
