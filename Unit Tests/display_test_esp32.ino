// Based on Bodmer's TFT_eSPI example (via github.com/nilathj/st7789-tft-esp32)
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

TFT_eSprite spr = TFT_eSprite(&tft);

void setup()   {
  Serial.begin(250000);

  tft.begin();
  tft.setRotation(0);
}

void drawX(int x, int y)
{
  tft.drawLine(x-5, y-5, x+5, y+5, TFT_WHITE);
  tft.drawLine(x-5, y+5, x+5, y-5, TFT_WHITE);
}

void showMessage(String msg)
{

  tft.fillRect(0, 0, tft.width(), 20, TFT_BLACK);
  tft.fillRect(0, 20, tft.width(), tft.height()-20, TFT_BLUE);

  uint8_t td = tft.getTextDatum();

  tft.setTextDatum(TC_DATUM);

  tft.drawString(msg, tft.width()/2, 2, 2);

  tft.setTextDatum(td);
}

void loop() {

  int xw = tft.width()/2;
  int yh = tft.height()/2;

  showMessage("90 degree angles");
  tft.setPivot(xw, yh);
  drawX(xw, yh);

  spr.setColorDepth(8);
  spr.createSprite(64, 30);
  spr.setPivot(32, 55);
  spr.fillSprite(TFT_BLACK);

  spr.setTextColor(TFT_GREEN);
  spr.setTextDatum(MC_DATUM);
  spr.drawString("Hello", 32, 15, 4);

  spr.pushRotated(0);
  spr.pushRotated(90);
  spr.pushRotated(180);
  spr.pushRotated(270);

  delay(2000);

  showMessage("45 degree angles");
  drawX(xw, yh);

  spr.pushRotated(45);
  spr.pushRotated(135);
  spr.pushRotated(225);
  spr.pushRotated(315);

  delay(2000);

  showMessage("Moved Sprite pivot point");
  drawX(xw, yh);

  spr.setPivot(-20, 15);

  spr.pushRotated(45);
  spr.pushRotated(135);
  spr.pushRotated(225);
  spr.pushRotated(315);

  delay(2000);

  showMessage("Moved TFT pivot point");
  tft.setPivot(100, 100);
  drawX(100, 100);

  spr.pushRotated(45);
  spr.pushRotated(135);
  spr.pushRotated(225);
  spr.pushRotated(315);

  delay(2000);

  showMessage("Transparent rotations");
  tft.fillCircle(xw, yh, 70, TFT_DARKGREY);

  tft.setPivot(xw, yh);
  drawX(xw, yh);

  spr.deleteSprite();

  spr.setColorDepth(8);
  spr.createSprite(40, 30);
  spr.setPivot(20, 70);

  spr.setTextColor(TFT_RED);
  spr.setTextDatum(MC_DATUM);

  int num = 1;

  for (int16_t angle = 30; angle <= 360; angle += 30)
  {
    spr.fillSprite(TFT_BLACK);
    spr.drawNumber(num, 20, 15, 4);
    spr.pushRotated(angle, TFT_BLACK);
    num++;
  }

  spr.setTextColor(TFT_WHITE);
  spr.setPivot(-75, 15);

  for (int16_t angle = -90; angle < 270; angle += 30)
  {
    spr.fillSprite(TFT_BLACK);
    spr.drawNumber(angle+90, 20, 15, 4);
    spr.pushRotated(angle, TFT_BLACK);
    num++;
  }

  delay(8000);

  spr.deleteSprite();

}
