#ifndef PCA9548A_H
#define PCA9548A_H

#include <Wire.h>

void TCA9548A(uint8_t bus) {
  Wire.beginTransmission(0x70);  // Alamat I2C Default TCA9548A
  Wire.write(1 << bus);          
  Wire.endTransmission();
}

#endif