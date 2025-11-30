#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <Wire.h>
#include "RTClib.h"

// ----- PHẦN CẤU HÌNH -----
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4      // số module 8x8 (4-in-1 -> 4)
#define CS_PIN 10          // pin CS (LOAD)
#define CLK_PIN 13         // (sử dụng SPI hardware)
#define DATA_PIN 11        // (MOSI)

MD_Parola display = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);
RTC_DS3231 rtc;

// Tùy biến
bool use24Hour = true;           // true = 24h, false = 12h
uint8_t intensity = 2;           // 0..15

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Khởi tạo RTC
  if (!rtc.begin()) {
    Serial.println("Không tìm thấy RTC");
    while (1);
  }
  // Nếu muốn set time từ máy tính, mở dòng sau (chạy 1 lần rồi comment lại)
  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  // Khởi tạo màn hình
  display.begin();
  display.setIntensity(intensity);
  display.setTextAlignment(PA_LEFT);   // canh trái cho font nhỏ rõ hơn

  display.displayClear();
  display.setZone(0, 0, MAX_DEVICES - 1);

  // Không dùng hiệu ứng cuộn -> ta in trực tiếp
  display.displayClear();
}

void loop() {
  DateTime now = rtc.now();

  int hour = now.hour();
  int minute = now.minute();
  int second = now.second();

  // Nếu dùng 12h mode
  if (!use24Hour) {
    int h12 = hour % 12;
    if (h12 == 0) h12 = 12;
    hour = h12;
  }

  // Format thành H H M M S S (không có dấu ':')
  char timeStr[7];
  snprintf(timeStr, sizeof(timeStr), "%02d:%02d", hour, minute);

  // Hiển thị text
  display.displayClear();
  display.setTextAlignment(PA_CENTER);
  display.print(timeStr);
  display.displayAnimate();
}