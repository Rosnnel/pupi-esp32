#pragma once

#include <Arduino.h>
#include <Adafruit_ST7735.h>
#include "Button.h"
#include "PetModel.h"
#include "PetView.h"

class AppController
{
public:
  explicit AppController(Adafruit_ST7735 &display);

  void begin();
  void loop();

private:
  Button _left;
  Button _ok;
  Button _right;
  Button _back;
  PetModel _pet;
  PetView _view;
  ScreenMode _screen = ScreenMode::Home;
  uint8_t _actionIndex = 0;
  uint8_t _messageIndex = 0;
  uint8_t _encoderState = 0;
  int8_t _encoderSteps = 0;
  int8_t _encoderTurns = 0;
  portMUX_TYPE _encoderMux = portMUX_INITIALIZER_UNLOCKED;
  unsigned long _lastToastAt = 0;
  const char *_toast = nullptr;

  bool handleButtons(unsigned long now);
  static void ARDUINO_ISR_ATTR encoderChanged(void *context);
  int8_t readEncoder();
  void openMessage();
  void drawCurrentScreen(unsigned long now);
};
