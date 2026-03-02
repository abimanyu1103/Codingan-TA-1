#ifndef ESPNOW_SENDER_H
#define ESPNOW_SENDER_H

#include <esp_now.h>
#include <WiFi.h>
// Include file variabel global
#include "ADS1115_Config.h" 
#include "DHT_Config.h"
#include "PM25.h"

// GANTI MAC ADDRESS RECEIVER DISINI
uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}; 

// STRUKTUR DATA LENGKAP
typedef struct struct_message {
  float ws;           // Angin
  float flow;         // Flow
  float servo;        // Posisi Servo
  float pm1;          // PM2.5 Sensor 1
  float pm2;          // PM2.5 Sensor 2
  float pm3;          // PM2.5 Sensor 3
  float t_in;         // Suhu Dalam
  float h_in;         // RH Dalam
  float t_out;        // Suhu Luar
  float h_out;        // RH Luar
} struct_message;

struct_message myData;
esp_now_peer_info_t peerInfo;

void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  // Kosongkan agar serial monitor bersih
}

void InitESPNow() {
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) return;
  esp_now_register_send_cb(OnDataSent);
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  esp_now_add_peer(&peerInfo);
}

void Send_Data() {
  // Masukkan SEMUA DATA ke paket
  myData.ws = (float)val_WS;
  myData.flow = (float)val_Flow;
  myData.servo = (float)val_Output;
  
  myData.pm1 = PM25_1;
  myData.pm2 = PM25_2;
  myData.pm3 = PM25_3;
  
  myData.t_in = t_didalam;
  myData.h_in = h_didalam;
  myData.t_out = tOut;
  myData.h_out = hOut;

  esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
}
#endif