#pragma once

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include "PetModel.h"

enum class ScreenMode : uint8_t
{
  None,
  Home,
  Actions,
  Message
};

class PetView
{
public:
  explicit PetView(Adafruit_ST7735 &display);

  void begin();
  void drawHome(const PetModel &pet, unsigned long ageMinutes, const char *toast);
  void drawActions(uint8_t selected, const char *const *actions, uint8_t count);
  void drawMessage(const char *message);

private:
  Adafruit_ST7735 &_tft;
  GFXcanvas16 _petCanvas;
  ScreenMode _displayedScreen = ScreenMode::None;
  uint8_t _selectedAction = 0;
  uint8_t _lastNeeds[5] = {};
  unsigned long _lastAge = 0;
  PetMood _lastMood = PetMood::Normal;
  PetAnimation _lastAnimation;
  const char *_lastToast = nullptr;

  bool enter(ScreenMode screen);
  void drawStatusHeader(unsigned long ageMinutes);
  void drawFooter(ScreenMode screen);
  void drawActionItem(uint8_t index, const char *label, bool selected);
  void drawBars(const PetModel &pet, bool entering);
  void drawPet(const PetModel &pet);
  void drawPetBody(Adafruit_GFX &gfx, uint16_t bodyColor, int yHop);
  void drawEyes(Adafruit_GFX &gfx, int leftX, int rightX, int y, const PetModel &pet);
  void drawMouth(Adafruit_GFX &gfx, int x, int y, PetMood mood);
  void drawCenteredText(const char *text, int16_t y, uint8_t size, uint16_t color);
};
