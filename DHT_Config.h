#ifndef DHT_CONFIG_H
#define DHT_CONFIG_H

#include <DHT.h>

// --- KONFIGURASI PIN DHT TRANSMITTER ---
#define DHTPIN_IN  25  // Sensor Dalam (Untuk Kontrol RH)
#define DHTPIN_OUT 32  // Sensor Luar (Opsional)
#define DHTTYPE    DHT22 

DHT dhtIn(DHTPIN_IN, DHTTYPE);
DHT dhtOut(DHTPIN_OUT, DHTTYPE);

// Variabel Global Data
float t_didalam = 0.0, h_didalam = 0.0;
float tOut = 0.0, hOut = 0.0;

void DHTS() {
  dhtIn.begin();
  dhtOut.begin();
  Serial.println("[Hardware] DHT Siap.");
}

void DHTL() {
  // Baca Sensor
  float h1 = dhtIn.readHumidity();
  float t1 = dhtIn.readTemperature();
  float h2 = dhtOut.readHumidity();
  float t2 = dhtOut.readTemperature();

  // Validasi agar tidak NaN (Not a Number)
  if (!isnan(h1)) h_didalam = h1;
  if (!isnan(t1)) t_didalam = t1;
  
  if (!isnan(h2)) hOut = h2;
  if (!isnan(t2)) tOut = t2;
}

#endif