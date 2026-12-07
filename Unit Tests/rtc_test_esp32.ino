#include <Wire.h>
#include <RTClib.h>

#define SET_TIME true

RTC_DS3231 rtc;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin(21, 22);

  if (!rtc.begin()) {
    Serial.println("FAIL: DS3231 not found. Check SDA=21, SCL=22, VCC=3V3, GND.");
    while (true) delay(1000);
  }
  Serial.println("DS3231 found on I2C (0x68).");

  if (rtc.lostPower()) {
    Serial.println("NOTE: RTC lost power (no/empty coin cell, or first use).");
  }

  if (SET_TIME) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    Serial.println("Clock set to compile time. Now set SET_TIME=false and upload again.");
  }
}

void loop() {
  DateTime now = rtc.now();
  Serial.printf("%04d-%02d-%02d %02d:%02d:%02d   temp: %.2f C\n",
                now.year(), now.month(), now.day(),
                now.hour(), now.minute(), now.second(),
                rtc.getTemperature());
  delay(1000);
}
