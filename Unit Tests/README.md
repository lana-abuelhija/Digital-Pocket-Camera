# UNIT_TESTS – Digital Pocket Camera (Group 4)

## Hardware
| Part | File | Runs on |
|---|---|---|
| DS3231 RTC | `rtc_test_esp32/rtc_test_esp32.ino` | ESP32 |
| MAX98357 amplifier + speaker | `speaker_test_esp32/speaker_test_esp32.ino` | ESP32 |
| 1.6" 240x280 SPI LCD (ST7789) | `display_test_esp32/display_test_esp32.ino` + `Setup24_ST7789.h` (TFT_eSPI setup, lab reference st7789-tft-esp32) | ESP32 |
| ESP32 remote: button + LED + deep sleep | `remote_button_test/remote_button_test.ino` | ESP32 |
| Camera (OV5647) | `camera_test.sh` | Raspberry Pi Zero 2 W |

## Communication & network
| Interface | File | Runs on |
|---|---|---|
| MQTT remote shutter | `mqtt_remote_test/mqtt_remote_test.ino` + `mqtt_listener.sh` | ESP32 + Pi |
| Time sync (NTP + RTC) | `time_sync_test.py` (or `timedatectl`) | Pi |
| Cloud upload (Firebase Storage) | `cloud_upload_test.py` | Pi |

## Notes
- ESP32 sketches: Arduino IDE, board "ESP32 Dev Module", esp32 core 3.x.
  Libraries: RTClib, Adafruit ST7735 and ST7789 (+ GFX), PubSubClient.
- Pi: `sudo apt install mosquitto mosquitto-clients`, `pip3 install google-cloud-storage --break-system-packages`.
- `serviceAccountKey.json` (Firebase key) is NOT in the repo – see `.gitignore`.
- In `mqtt_remote_test.ino` set your Wi-Fi name/password and the Pi IP (`hostname -I`).
