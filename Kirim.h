#ifndef KIRIM_H
#define KIRIM_H

#include <HTTPClient.h>
#include <WiFiClientSecure.h>

// Ambil variabel global dari file lain
extern double val_WS;
extern double val_Flow;
extern double val_Output;
extern double val_Setpoint; 

extern float PM25_1;
extern float PM25_2;
extern float PM25_3;

extern float t_didalam;
extern float h_didalam;
extern float tOut;
extern float hOut;

String jsonString;

void addJson(String key, String value) {
  if (jsonString.length() > 1) jsonString += ",";
  jsonString += "\"" + key + "\":\"" + String(value) + "\"";
}

String getJson() {
  return "{" + jsonString + "}";
}

String Kirim_raw(String link, String timeStr) {
  // 1. Cek WiFi
  if (WiFi.status() != WL_CONNECTED) {
    return "GAGAL (WiFi Putus)";
  }

  WiFiClientSecure client;
  client.setInsecure(); // Wajib untuk HTTPS

  // 2. Susun Data JSON
  jsonString = "";
  addJson("created_at", timeStr);
  
  // Data Sensor
  addJson("pm25_1", String(PM25_1));
  addJson("pm25_2", String(PM25_2));
  addJson("pm25_3", String(PM25_3));
  addJson("t_didalam", String(t_didalam));
  addJson("h_didalam", String(h_didalam));
  addJson("t_diluar", String(tOut));
  addJson("h_diluar", String(hOut));
  
  // Data Kontrol
  addJson("ws", String(val_WS));         
  addJson("flow", String(val_Flow));     
  addJson("servo_val", String(val_Output)); 
  addJson("co2", "0.00"); 

  HTTPClient https;
  
  // --- URL YANG BENAR ---
  String url = "https://abimanyuradite.pythonanywhere.com/ESP_temperature/post-data"; 

  String statusPengiriman = "";
  
  // Debug Serial sebelum kirim
  Serial.println("[HTTP] Target URL: " + url);

  if (https.begin(client, url)) {
    https.addHeader("Content-Type", "application/json");
    
    // Kirim POST
    int httpCode = https.POST(getJson());

    if (httpCode > 0) {
      String payload = https.getString();
      statusPengiriman = "SUKSES (" + String(httpCode) + ")";
      // Tampilkan respon server untuk debug
      Serial.println("[HTTP] Response: " + payload); 
    } else {
      statusPengiriman = "GAGAL (" + https.errorToString(httpCode) + ")";
    }
    https.end();
  } else {
    statusPengiriman = "GAGAL (Koneksi Client)";
  }
  
  jsonString = "";
  return statusPengiriman;
}

#endif