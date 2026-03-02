#ifndef ADS1115_CONFIG_H
#define ADS1115_CONFIG_H

#include <Adafruit_ADS1X15.h>

Adafruit_ADS1115 ads;

// Variabel Global
double val_WS = 0.0;
double val_Flow = 0.0;
double val_Output = 0.0;
double val_Setpoint = 0.0;

// INI VARIABEL YANG HILANG (Penyebab Error)
bool status_ADS = false; 

void ADS_Init() {
  Serial.print("[Hardware] Cek ADS1115... ");
  
  // Coba inisialisasi
  if (!ads.begin()) {
    Serial.println("GAGAL! (Cek Kabel SDA/SCL)");
    status_ADS = false; 
    // Kita biarkan false agar program tidak macet (hang)
  } else {
    Serial.println("OK.");
    status_ADS = true;
  }
}

#endif