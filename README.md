# azzy
Driver for Asriel Dreemurr (god of hyperdeath form) cosplay based on RP2040, originally made for Super MAGfest 2027 

## Hardware
- RP2040 SCORPIO: Main controller
- Neopixel LED strips for arms and sides
- Adafruit TCA4307 I2C Hot Swap boards
- Adafruit LIS3DH IMU boards
- Adafruit I2C Multiplexer
- Adafruit DRV2605 Haptic feedback board

## Wiring

RP2040 SCORPIO Pins:
- NEOPIXEL0: Left Arm LED Strip
- NEOPIXEL1: Left Side LED Strip
- NEOPIXEL2: Right Arm LED Strip
- NEOPIXEL3: Right Side LED Strip
- GPIO13: Left Wrist I2C Hot Swap ENABLE
- GPIO12: Right Wrist I2C Hot Swap ENABLE
- GPIO11: Flowey I2C Hot Swap ENABLE

I2C Wiring:
- RP20240 SCORPIO -> MUX (see mux.h)
- MUX0 -> Left Wrist I2C Hot Swap -> Left Wrist Rotary encoder -> Left Wrist IMU
- MUX1 -> Right Wrist I2C Hot Swap -> Right Wrist IMU
- MUX2 -> Flowey I2C Hot Swap -> Flowey
- MUX3 -> Body IMU -> Haptic feedback board
