#include <WiFi.h>
#include <PubSubClient.h>
#include "esp_sleep.h"
#include "driver/rtc_io.h"

#define STAY_AWAKE 0

const char* WIFI_SSID = "YOUR_PHONE_HOTSPOT";
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";
const char* MQTT_HOST = "192.168.X.X";
const int   MQTT_PORT = 1883;

#define BUTTON_PIN GPIO_NUM_4
#define LED_PIN 2
#define CONFIRM_TIMEOUT_MS 5000
#define IDLE_BEFORE_SLEEP_MS 8000

WiFiClient wifi;
PubSubClient mqtt(wifi);

RTC_DATA_ATTR int seq = 0;
RTC_DATA_ATTR int sent = 0;
RTC_DATA_ATTR int confirmed = 0;

volatile bool gotConfirm = false;
unsigned long pressTime = 0;
unsigned long lastActivity = 0;

void blink(int n, int ms) {
  for (int i = 0; i < n; i++) { digitalWrite(LED_PIN, HIGH); delay(ms); digitalWrite(LED_PIN, LOW); delay(ms); }
}

void onMessage(char* topic, byte* payload, unsigned int len) {
  String msg; for (unsigned int i = 0; i < len; i++) msg += (char)payload[i];
  if (msg == "photo_taken:" + String(seq)) {
    gotConfirm = true;
  }
}

bool connectAll() {
  unsigned long t0 = millis();
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    while (WiFi.status() != WL_CONNECTED && millis() - t0 < 10000) delay(20);
    if (WiFi.status() != WL_CONNECTED) { Serial.println("FAIL: Wi-Fi"); return false; }
    Serial.printf("Wi-Fi connected in %lu ms\n", millis() - t0);
  }
  unsigned long t1 = millis();
  if (!mqtt.connected()) {
    mqtt.setServer(MQTT_HOST, MQTT_PORT);
    mqtt.setCallback(onMessage);
    if (!mqtt.connect("pocketcam-remote")) { Serial.printf("FAIL: MQTT state %d\n", mqtt.state()); return false; }
    mqtt.subscribe("camera/event");
    Serial.printf("MQTT connected in %lu ms\n", millis() - t1);
  }
  return true;
}

void sendCapture() {
  seq++;
  gotConfirm = false;
  String payload = "capture:" + String(seq);
  mqtt.publish("camera/cmd", payload.c_str());
  sent++;

  unsigned long t0 = millis();
  while (!gotConfirm && millis() - t0 < CONFIRM_TIMEOUT_MS) { mqtt.loop(); delay(1); }

  if (gotConfirm) {
    confirmed++;
    Serial.printf("#%d confirmed. Press->confirm: %lu ms (MQTT round trip: %lu ms)\n",
                  seq, millis() - pressTime, millis() - t0);
    blink(2, 80);
  } else {
    Serial.printf("#%d NO CONFIRMATION within %d ms\n", seq, CONFIRM_TIMEOUT_MS);
    blink(1, 600);
  }
  Serial.printf("Totals: sent %d, confirmed %d\n", sent, confirmed);
}

void goToSleep() {
  Serial.println("Sleeping...");
  Serial.flush();
  mqtt.disconnect();
  WiFi.disconnect(true);
  esp_sleep_enable_ext0_wakeup(BUTTON_PIN, 0);
  rtc_gpio_pullup_en(BUTTON_PIN);
  rtc_gpio_pulldown_dis(BUTTON_PIN);
  esp_deep_sleep_start();
}

void setup() {
  pressTime = 0;
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  if (esp_sleep_get_wakeup_cause() == ESP_SLEEP_WAKEUP_EXT0) {
    Serial.println("Woke by button");
    if (connectAll()) sendCapture();
  } else {
    Serial.println("Boot. Mode: " + String(STAY_AWAKE ? "STAY AWAKE" : "DEEP SLEEP"));
    connectAll();
  }
  lastActivity = millis();
}

int lastState = HIGH;

void loop() {
  if (mqtt.connected()) mqtt.loop();

  int state = digitalRead(BUTTON_PIN);
  if (state == LOW && lastState == HIGH) {
    pressTime = millis();
    if (connectAll()) sendCapture();
    lastActivity = millis();
  }
  lastState = state;
  delay(10);

  if (!STAY_AWAKE && millis() - lastActivity > IDLE_BEFORE_SLEEP_MS && state == HIGH) goToSleep();
}
