#ifndef __MUX_H__
#define __MUX_H__

#include <cstdint>

#define PCAADDR 0x70


// This means that LEFT_ARM's READY pin is at GPIO 11, RIGHT_ARM 12, and FLOWEY 13 (CENTER has no buffer)
#define I2C_HOTSWAP_READY_GPIO_OFFSET 11

/// @brief The Multiplexer I2C address as plugged into the PCA9546 board
enum MuxI2CAddress {        
    /// @brief The left arm; contains the left arm IMU and the rotary encoder
    LEFT_ARM,

    /// @brief The right arm; contains the right arm IMU
    RIGHT_ARM,    

    /// @brief Flowey external device
    FLOWEY,
    
    /// @brief The center back; contains the whole body IMU and the haptic motor 
    CENTER,
};

void muxSelect(enum MuxI2CAddress address);
bool muxIsPeripheralReady(enum MuxI2CAddress muxAddress, uint8_t i2cAddress);
void muxSetup();

#endif
