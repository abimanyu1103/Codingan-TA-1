#ifndef DATETIME_H
#define DATETIME_H

#include <WiFiUdp.h>
#include <NTPClient.h>
#include <ESP32Time.h>

// Objek NTP (Sinkronisasi Internet)
WiFiUDP ntpUDP;
// Offset 25200 = GMT+7 (WIB)
NTPClient ntp(ntpUDP, "pool.ntp.org", 25200, 3600); 

// Objek RTC Internal ESP32 (Agar jam jalan terus tanpa request NTP terus-menerus)
ESP32Time rtc(0); 

// Helper: Tambah angka 0 di depan jika angka < 10 (misal: 5 -> 05)
String print2digits(int number) {
  if (number < 10) return "0" + String(number);
  return String(number);
}

// Fungsi Utama: Mengambil format waktu string
String get_date_time(int choose) {
  // choose 0: "YYYY-MM-DD HH:MM:SS" (Format Database)
  // choose 1: "YYYY-MM-DD"
  // choose 2: "HH:MM:SS"
  
  String s_year   = String(rtc.getYear());
  String s_month  = print2digits(rtc.getMonth() + 1); // Bulan mulai dari 0
  String s_day    = print2digits(rtc.getDay());
  String s_hour   = print2digits(rtc.getHour(true));  // true = 24 jam
  String s_minute = print2digits(rtc.getMinute());
  String s_second = print2digits(rtc.getSecond());

  if (choose == 0) {
    return s_year + "-" + s_month + "-" + s_day + " " + s_hour + ":" + s_minute + ":" + s_second;
  } 
  else if (choose == 1) {
    return s_year + "-" + s_month + "-" + s_day;
  } 
  else if (choose == 2) {
    return s_hour + ":" + s_minute + ":" + s_second;
  }
  return "";
}

// Fungsi Khusus untuk JSON (Format Timestamp Lengkap)
String get_precission_second(int mode) {
   return get_date_time(0);
}

#endif