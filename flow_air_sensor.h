#ifndef FLOW_AIR_SENSOR_H
#define FLOW_AIR_SENSOR_H

#include "ADS1115_Config.h"

void Flow_Read() {
  // Baca ADC Channel 1 (Single Ended)
  int16_t adc1 = ads.readADC_SingleEnded(2);
  
  // Konversi ke m/s atau L/m
  // PENTING: Satuannya HARUS SAMA dengan val_WS agar PID bekerja
  
  // Rumus dummy (Ganti dengan rumus asli Anda):
  val_Flow = adc1 * 0.01; 
  
  if (val_Flow < 0) val_Flow = 0;
}

#endif