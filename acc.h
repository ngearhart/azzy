#ifndef __ACC_H__
#define __ACC_H__

#include "mux.h"
#include "constants.h"

#define IMU_I2C_ADDRESS 0x18

bool setupAccelerometers();
void readAccelerometers(enum MuxI2CAddress address, int delayMs, void (*callback)(void));

#endif
