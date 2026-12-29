#include <Arduino.h>
#include <Adafruit_ST7735.h>
#include "AppController.h"
#include "Config.h"

Adafruit_ST7735 display(Config::TFT_CS, Config::TFT_DC, Config::TFT_RST);
AppController app(display);

void setup()
{
  app.begin();
}

void loop()
{
  app.loop();
  delay(1);
}
