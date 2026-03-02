#ifndef KONTROL_UDARA_H
#define KONTROL_UDARA_H

#include <PID_v1.h>
#include <ESP32Servo.h>
#include "ADS1115_Config.h" // Mengambil variabel val_WS, val_Flow, val_Setpoint

#define PIN_SERVO 32 // Pastikan Pin Servo sesuai rangkaian

Servo myServo;

// --- KONSTANTA PID ---
double Kp = 0.5811;
double Ki = 12.6494;
double Kd = 0.00985;

// Setup PID (Reverse: Jika Flow > Setpoint, Servo menutup)
PID myPID(&val_Flow, &val_Output, &val_Setpoint, Kp, Ki, Kd, REVERSE);

// --- FUNGSI INISIALISASI (Dipanggil di Setup) ---
void PID_Init() {
  myServo.attach(PIN_SERVO);
  myServo.write(0); // Posisi awal tertutup
  
  // Batas Sudut Servo (0 sampai 90 derajat)
  myPID.SetOutputLimits(0, 90); 
  
  // Nyalakan PID
  myPID.SetMode(AUTOMATIC);
  
  Serial.println("[Hardware] Servo & PID Udara Siap.");
}

// --- FUNGSI UTAMA (Dipanggil di Loop) ---
void PID_Compute_Run() {
  // 1. LOGIKA ISOKINETIK
  if (val_WS < 1.0) {
    // Jika angin < 1 m/s, target flow dipaksa 1.0
    val_Setpoint = 1.0;
  } else {
    // Jika angin >= 1 m/s, target flow mengikuti kecepatan angin
    val_Setpoint = val_WS;
  }

  // 2. HITUNG PID
  myPID.Compute();
  
  // 3. GERAKKAN SERVO
  myServo.write(val_Output);
}

#endif