#ifndef WS_H
#define WS_H

#include "ADS1115_Config.h"

void WSL() {
  // Baca ADC Channel 2 (Single Ended)
  int16_t adc2 = ads.readADC_SingleEnded(1);
  
  // Konversi ke m/s
  // RUMUS KALIBRASI (Sesuaikan dengan sensor Anda)
  // Contoh: 0V = 0 m/s, 5V = 30 m/s
  // 1 bit ADS = 0.1875mV (Gain default)
  
  // Rumus dummy (Ganti dengan rumus asli Anda):
  val_WS = 0.0005 * adc2; 
  
  // Filter nilai negatif
  if (val_WS < 0) val_WS = 0;
}

#endif