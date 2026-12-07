#include <ESP_I2S.h>
#include <math.h>

#define I2S_BCLK 26
#define I2S_LRC  25
#define I2S_DOUT 22
#define SAMPLE_RATE 44100

I2SClass i2s;

void playTone(float freq, int ms, float volume) {
  const int samples = SAMPLE_RATE * ms / 1000;
  const int CHUNK = 256;
  int16_t buf[CHUNK];
  int i = 0;
  while (i < samples) {
    int n = min(CHUNK, samples - i);
    for (int k = 0; k < n; k++, i++) {
      buf[k] = (int16_t)(volume * 32767.0f * sinf(2.0f * PI * freq * i / SAMPLE_RATE));
    }
    i2s.write((uint8_t*)buf, n * sizeof(int16_t));
  }
}

void silence(int ms) {
  playTone(0, ms, 0);
}

void setup() {
  Serial.begin(115200);
  i2s.setPins(I2S_BCLK, I2S_LRC, I2S_DOUT);
  if (!i2s.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO)) {
    Serial.println("FAIL: I2S init failed - check pins / ESP32 core version");
    while (true) delay(1000);
  }
  Serial.println("I2S OK. Playing test sounds in a loop.");
}

void loop() {
  float levels[] = {0.1, 0.3, 0.6};
  const char* names[] = {"LOW", "MEDIUM", "HIGH"};
  for (int v = 0; v < 3; v++) {
    Serial.printf("1 kHz beep, volume %s\n", names[v]);
    playTone(1000, 500, levels[v]);
    silence(500);
  }

  Serial.println("Countdown pattern: 3 short + 1 long");
  for (int k = 0; k < 3; k++) {
    playTone(1000, 150, 0.3);
    silence(850);
  }
  playTone(1500, 600, 0.3);

  silence(3000);
}
