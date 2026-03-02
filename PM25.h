#ifndef PM25_H
#define PM25_H

#include "PCA9548A.h"
#include <DFRobot_AirQualitySensor.h>

DFRobot_AirQualitySensor particle(&Wire);

// Variabel Global PM2.5
float PM25_1 = 0, PM25_2 = 0, PM25_3 = 0;
bool st_PM1 = false, st_PM2 = false, st_PM3 = false;

void PM25S(int mode) {
  Serial.println("[Hardware] Cek 3x PM2.5...");
  
  // Sensor 1 (Channel 2)
  TCA9548A(2); delay(100);
  if (particle.begin()) { st_PM1 = true; Serial.println("- PM 1 OK"); }
  else { st_PM1 = false; Serial.println("- PM 1 Gagal"); }

  // Sensor 2 (Channel 3)
  TCA9548A(3); delay(100);
  if (particle.begin()) { st_PM2 = true; Serial.println("- PM 2 OK"); }
  else { st_PM2 = false; Serial.println("- PM 2 Gagal"); }

  // Sensor 3 (Channel 4)
  TCA9548A(4); delay(100);
  if (particle.begin()) { st_PM3 = true; Serial.println("- PM 3 OK"); }
  else { st_PM3 = false; Serial.println("- PM 3 Gagal"); }
}

void PM25L() {
  if (st_PM1) {
    TCA9548A(2);
    int16_t val = particle.gainParticleConcentration_ugm3(PARTICLE_PM2_5_ATMOSPHERE);
    if (val > -1) PM25_1 = 0.8838 * val;
  }
  
  if (st_PM2) {
    TCA9548A(3);
    int16_t val = particle.gainParticleConcentration_ugm3(PARTICLE_PM2_5_ATMOSPHERE);
    if (val > -1) PM25_2 = 0.8838 * val;
  }

  if (st_PM3) {
    TCA9548A(4);
    int16_t val = particle.gainParticleConcentration_ugm3(PARTICLE_PM2_5_ATMOSPHERE);
    if (val > -1) PM25_3 = 0.8838 * val;
  }
}
#endif