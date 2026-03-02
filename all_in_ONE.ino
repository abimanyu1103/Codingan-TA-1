#include <Wire.h>
#include <WiFi.h>
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

// KONFIGURASI WIFI
String ssid = "INSIGHT WiFi2";     
String pass = "00000000";   

// INCLUDE FILES
#include "DateTime.h"         
#include "ADS1115_Config.h"   
#include "PCA9548A.h"         
#include "PM25.h"             
#include "DHT_Config.h"       
#include "WS.h"               
#include "flow_air_sensor.h"  
#include "Kontrol_Udara.h"    
#include "Kontrol_RH.h"       
#include "Kirim.h"            

#define SDA_MAIN 22
#define SCL_MAIN 21

// Variabel Status Upload
String lastUploadStatus = "Belum Ada";
String lastUploadTime = "-";

void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);
  Serial.begin(115200);

  // --- DELAY 5 DETIK AGAR SERIAL MONITOR SEMPAT DIBUKA ---
  delay(5000); 
  Serial.println("\n\n===================================");
  Serial.println("   TRANSMITTER READY TO START...   ");
  Serial.println("===================================");

  Wire.begin(SDA_MAIN, SCL_MAIN);

  // Init Hardware
  Serial.println("[Init] Hardware...");
  ADS_Init();   
  DHTS();       
  PM25S(1);     
  PID_Init();   
  PIDS();       

  // WiFi
  Serial.print("[Init] WiFi ke " + ssid + " ");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid.c_str(), pass.c_str());
  
  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 20) {
    delay(500); Serial.print("."); retry++;
  }
  
  if(WiFi.status() == WL_CONNECTED) Serial.println(" OK!");
  else Serial.println(" Gagal (Cek SSID/Pass)");

  // NTP
  Serial.print("[Init] Sync Waktu... ");
  ntp.begin();
  if(ntp.update()) {
    rtc.setTime(ntp.getEpochTime());
    Serial.println("OK: " + get_date_time(0));
  } else {
    Serial.println("Skip.");
  }
}

void loop() {
  // A. BACA SENSOR
  WSL();        
  Flow_Read();  
  DHTL();       
  PM25L();      

  // B. KONTROL
  PID_Compute_Run(); 
  PIDL();            

  // C. UPLOAD (Setiap Menit Genap, Detik 10-15)
  int sec = rtc.getSecond();
  int min = rtc.getMinute();
  static unsigned long lastTrigger = 0;

  if ((min % 2 == 0) && (sec >= 10 && sec <= 15)) {
    if (millis() - lastTrigger > 10000) {
       String timeNow = get_precission_second(0);
       Serial.println("\n[Auto-Upload] Mengirim Data...");
       
       lastUploadStatus = Kirim_raw("_2m", timeNow);
       lastUploadTime = timeNow;
       
       Serial.println("[Auto-Upload] Hasil: " + lastUploadStatus);
       lastTrigger = millis();
    }
  }

  // D. TAMPILAN MONITOR (Setiap 5 Detik)
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint > 5000) {
    Serial.println("\n--- MONITORING (5s) ---");
    Serial.println("Waktu : " + get_date_time(0));
    Serial.println("WS    : " + String(val_WS) + " | Flow: " + String(val_Flow) + " | Servo: " + String(val_Output));
    Serial.println("PM2.5 : " + String(PM25_1) + " | " + String(PM25_2) + " | " + String(PM25_3));
    Serial.println("Upload: " + lastUploadStatus);
    lastPrint = millis();
  }
  
  delay(50);
}