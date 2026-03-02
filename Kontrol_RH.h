#ifndef KONTROL_RH_H
#define KONTROL_RH_H

// --- KONFIGURASI PIN RELAY/HEATER TRANSMITTER ---
#define PIN_RELAY_PELTIER 14
#define PIN_PWM_HEATER    27

// Setpoint Kelembapan
float SETPOINT_RH = 60.0; 
float HYSTERESIS = 2.0;

void PIDS() {
  pinMode(PIN_RELAY_PELTIER, OUTPUT);
  pinMode(PIN_PWM_HEATER, OUTPUT);
  digitalWrite(PIN_RELAY_PELTIER, LOW);
  
  // Setup PWM untuk Heater (ESP32)
  ledcSetup(0, 5000, 8);
  ledcAttachPin(PIN_PWM_HEATER, 0);
  ledcWrite(0, 0);       
  Serial.println("[Hardware] Kontrol RH Siap.");
}

void PIDL() {
  // Pastikan h_didalam valid (bukan 0.0 yang aneh)
  if (h_didalam == 0.0) return; 

  // Logika Bang-Bang Control dengan Histeresis
  if (h_didalam > (SETPOINT_RH + HYSTERESIS)) {
    // Terlalu Lembab -> Nyalakan Peltier (Dehumidifier)
    digitalWrite(PIN_RELAY_PELTIER, HIGH);
    ledcWrite(0, 0); // Heater Mati
  } 
  else if (h_didalam < (SETPOINT_RH - HYSTERESIS)) {
    // Terlalu Kering -> Nyalakan Heater
    digitalWrite(PIN_RELAY_PELTIER, LOW); // Peltier Mati
    ledcWrite(0, 150); // Heater ON (PWM ~60%)
  } 
  else {
    // Kondisi Ideal -> Matikan Semua
    digitalWrite(PIN_RELAY_PELTIER, LOW);
    ledcWrite(0, 0);
  }
}

#endif