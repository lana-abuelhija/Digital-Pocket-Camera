#include <Arduino.h>
#include "esp_sleep.h"
#include "driver/rtc_io.h"

#define BUTTON_PIN GPIO_NUM_4
#define LED_PIN 2
#define IDLE_BEFORE_SLEEP_MS 5000

RTC_DATA_ATTR int wakeCount = 0;

void blink(int times, int ms) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH); delay(ms);
    digitalWrite(LED_PIN, LOW);  delay(ms);
  }
}

void goToSleep() {
  Serial.println("Going to deep sleep. Press the button to wake.");
  Serial.flush();
  esp_sleep_enable_ext0_wakeup(BUTTON_PIN, 0);
  rtc_gpio_pullup_en(BUTTON_PIN);
  rtc_gpio_pulldown_dis(BUTTON_PIN);
  esp_deep_sleep_start();
}

void setup() {
  unsigned long bootMs = millis();
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
  if (cause == ESP_SLEEP_WAKEUP_EXT0) {
    wakeCount++;
    Serial.printf("WOKE by button. Wake #%d. Code running %lu ms after wake.\n", wakeCount, bootMs);
    blink(2, 100);
  } else {
    Serial.println("Normal boot (power on / reset). Test starting.");
    blink(5, 50);
  }
}

unsigned long lastActivity = 0;
int lastState = HIGH;

void loop() {
  int state = digitalRead(BUTTON_PIN);
  if (state == LOW && lastState == HIGH) {
    Serial.println("Button pressed (while awake)");
    blink(1, 150);
    lastActivity = millis();
  }
  lastState = state;
  delay(20);

  if (millis() - lastActivity > IDLE_BEFORE_SLEEP_MS && state == HIGH) {
    goToSleep();
  }
}
