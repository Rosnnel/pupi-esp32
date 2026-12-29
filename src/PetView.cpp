#include "PetView.h"
#include "Config.h"

namespace
{
constexpr int16_t SCREEN_W = 160;
constexpr int16_t STATUS_Y = 101;
constexpr int16_t FOOTER_Y = 111;
constexpr int16_t PET_REGION_Y = 15;
constexpr int16_t PET_REGION_W = 80;
constexpr int16_t PET_REGION_H = STATUS_Y - PET_REGION_Y;
constexpr int16_t MESSAGE_Y = 54;
constexpr uint8_t ACTION_ROWS = 3;
}

PetView::PetView(Adafruit_ST7735 &display)
    : _tft(display),
      _petCanvas(PET_REGION_W, PET_REGION_H)
{
}

void PetView::begin()
{
  _tft.initR(INITR_BLACKTAB);
  _tft.setRotation(1);
  _tft.setTextWrap(false);
}

bool PetView::enter(ScreenMode screen)
{
  if (_displayedScreen == screen)
  {
    return false;
  }
  _displayedScreen = screen;
  _tft.fillScreen(Config::COLOR_BG);
  drawFooter(screen);
  return true;
}

void PetView::drawHome(const PetModel &pet, unsigned long ageMinutes, const char *toast)
{
  const bool entering = enter(ScreenMode::Home);
  if (entering || ageMinutes != _lastAge)
  {
    drawStatusHeader(ageMinutes);
    _lastAge = ageMinutes;
  }

  const PetMood mood = pet.mood();
  const PetAnimation &animation = pet.animation();
  const bool moodChanged = entering || mood != _lastMood;
  const bool hopChanged = (animation.bounceFrame == 1) != (_lastAnimation.bounceFrame == 1);
  const bool usesMovingEyes = mood != PetMood::Love && mood != PetMood::Sleepy;
  const bool eyesChanged = usesMovingEyes &&
                           (animation.eyesClosed != _lastAnimation.eyesClosed ||
                            (!animation.eyesClosed && animation.eyeOffset != _lastAnimation.eyeOffset));

  if (moodChanged || hopChanged || eyesChanged)
  {
    drawPet(pet);
    _lastAnimation = animation;
  }
  drawBars(pet, entering);

  if (moodChanged || toast != _lastToast)
  {
    _tft.fillRect(0, STATUS_Y, SCREEN_W, FOOTER_Y - STATUS_Y, Config::COLOR_BG);
    _tft.setTextSize(1);
    _tft.setTextColor(Config::COLOR_TEXT);
    _tft.setCursor(8, STATUS_Y + 2);
    _tft.print(pet.moodLabel());
    if (toast != nullptr)
    {
      _tft.setCursor(54, STATUS_Y + 2);
      _tft.print(toast);
    }
    _lastMood = mood;
    _lastToast = toast;
  }
}

void PetView::drawActions(uint8_t selected, const char *const *actions, uint8_t count)
{
  if (enter(ScreenMode::Actions))
  {
    drawCenteredText("Acciones", 18, 2, Config::COLOR_TEXT);
    for (uint8_t i = 0; i < count; i++)
    {
      drawActionItem(i, actions[i], i == selected);
    }
  }
  else if (selected != _selectedAction)
  {
    drawActionItem(_selectedAction, actions[_selectedAction], false);
    drawActionItem(selected, actions[selected], true);
  }

  _selectedAction = selected;
}

void PetView::drawActionItem(uint8_t index, const char *label, bool selected)
{
  const bool bottomRow = index >= ACTION_ROWS * 2;
  const int16_t x = bottomRow ? (SCREEN_W - 70) / 2 + 4 : (index < ACTION_ROWS ? 10 : 84);
  const int16_t y = bottomRow ? 97 : 43 + (index % ACTION_ROWS) * 18;
  const uint16_t color = selected ? ST77XX_YELLOW : Config::COLOR_TEXT;

  if (selected)
  {
    _tft.fillRoundRect(x - 4, y - 4, 70, 15, 3, Config::COLOR_FRAME);
  }
  else
  {
    _tft.fillRect(x - 4, y - 4, 70, 15, Config::COLOR_BG);
  }

  if (bottomRow)
  {
    drawCenteredText(label, y, 1, color);
    return;
  }
  _tft.setTextSize(1);
  _tft.setTextColor(color);
  _tft.setCursor(x, y);
  _tft.print(label);
}

void PetView::drawMessage(const char *message)
{
  if (enter(ScreenMode::Message))
  {
    drawCenteredText("<3", 78, 2, Config::COLOR_LOVE);
  }
  else
  {
    _tft.fillRect(0, MESSAGE_Y, SCREEN_W, 8, Config::COLOR_BG);
  }
  drawCenteredText(message, MESSAGE_Y, 1, Config::COLOR_TEXT);
}

void PetView::drawStatusHeader(unsigned long ageMinutes)
{
  _tft.fillRect(0, 0, SCREEN_W, 14, Config::COLOR_PANEL);
  _tft.setTextSize(1);
  _tft.setTextColor(Config::COLOR_TEXT);
  _tft.setCursor(3, 3);
  _tft.print("PUPI");
  _tft.setCursor(92, 3);
  _tft.print("Edad ");
  _tft.print(ageMinutes);
  _tft.print("m");
}

void PetView::drawFooter(ScreenMode screen)
{
  _tft.fillRect(0, FOOTER_Y, SCREEN_W, _tft.height() - FOOTER_Y, Config::COLOR_PANEL);
  _tft.setTextSize(1);
  _tft.setTextColor(Config::COLOR_TEXT);
  _tft.setCursor(4, 116);

  if (screen == ScreenMode::Actions)
    _tft.print("< > Elegir  OK Hacer");
  else if (screen == ScreenMode::Message)
    _tft.print("< > Mensaje  OK Volver");
  else
    _tft.print("< > / OK Abrir menu");
}

void PetView::drawBars(const PetModel &pet, bool entering)
{
  constexpr int16_t barX = 107;
  constexpr int16_t barW = 48;
  constexpr int16_t barH = 7;
  const Need *const needs[] = {&pet.hunger(), &pet.energy(), &pet.happy(), &pet.clean(), &pet.love()};
  for (uint8_t i = 0; i < sizeof(needs) / sizeof(needs[0]); i++)
  {
    const Need &need = *needs[i];
    if (!entering && need.value == _lastNeeds[i])
    {
      continue;
    }

    const int16_t y = 22 + i * 17;
    if (entering)
    {
      _tft.setTextSize(1);
      _tft.setTextColor(Config::COLOR_TEXT);
      _tft.setCursor(84, y);
      _tft.print(need.label);
      _tft.drawRect(barX, y, barW, barH, Config::COLOR_FRAME);
    }

    const int16_t filledWidth = need.value * (barW - 2) / 100;
    const uint16_t color = need.value < 25 ? Config::COLOR_BAD : need.color;
    _tft.fillRect(barX + 1, y + 1, filledWidth, barH - 2, color);
    _tft.fillRect(barX + 1 + filledWidth, y + 1, barW - 2 - filledWidth, barH - 2, Config::COLOR_BG);
    _lastNeeds[i] = need.value;
  }
}

void PetView::drawPet(const PetModel &pet)
{
  uint16_t *const pixels = _petCanvas.getBuffer();
  if (pixels == nullptr)
  {
    return;
  }
  _petCanvas.fillScreen(Config::COLOR_BG);

  uint16_t body = 0x7BEF;
  if (pet.mood() == PetMood::Sick)
    body = 0x3666;
  else if (pet.mood() == PetMood::Happy || pet.mood() == PetMood::Love)
    body = 0xFF38;
  else if (pet.mood() == PetMood::Sad)
    body = 0x7D7C;

  const int yHop = pet.animation().bounceFrame == 1 ? -2 : 0;
  drawPetBody(_petCanvas, body, yHop);

  if (pet.mood() == PetMood::Love)
  {
    _petCanvas.setTextColor(Config::COLOR_LOVE);
    _petCanvas.setTextSize(1);
    _petCanvas.setCursor(26, 33 + yHop);
    _petCanvas.print("<3");
    _petCanvas.setCursor(52, 33 + yHop);
    _petCanvas.print("<3");
  }
  else
  {
    drawEyes(_petCanvas, 32, 57, 37 + yHop, pet);
  }

  drawMouth(_petCanvas, 44, 54 + yHop, pet.mood());

  if (pet.mood() == PetMood::Dirty)
  {
    _petCanvas.fillCircle(24, 57 + yHop, 3, 0x8A22);
    _petCanvas.fillCircle(65, 44 + yHop, 2, 0x8A22);
  }
  else if (pet.mood() == PetMood::Hungry)
  {
    _petCanvas.drawCircle(74, 62, 5, Config::COLOR_HUNGER);
  }
  else if (pet.mood() == PetMood::Sleepy)
  {
    _petCanvas.setTextColor(Config::COLOR_TEXT);
    _petCanvas.setTextSize(1);
    _petCanvas.setCursor(62, 16);
    _petCanvas.print("zzz");
  }
  else if (pet.mood() == PetMood::Sick)
  {
    _petCanvas.fillCircle(70, 27, 3, Config::COLOR_BAD);
    _petCanvas.drawLine(69, 27, 74, 20, Config::COLOR_BAD);
  }

  _tft.drawRGBBitmap(0, PET_REGION_Y, pixels, PET_REGION_W, PET_REGION_H);
}

void PetView::drawPetBody(Adafruit_GFX &gfx, uint16_t bodyColor, int yHop)
{
  gfx.fillRoundRect(15, 27 + yHop, 58, 54, 14, bodyColor);
  gfx.fillCircle(28, 23 + yHop, 12, bodyColor);
  gfx.fillCircle(60, 23 + yHop, 12, bodyColor);
  gfx.fillTriangle(20, 14 + yHop, 26, 2 + yHop, 34, 16 + yHop, bodyColor);
  gfx.fillTriangle(54, 16 + yHop, 63, 2 + yHop, 68, 17 + yHop, bodyColor);
  gfx.fillRoundRect(24, 76 + yHop, 13, 10, 4, bodyColor);
  gfx.fillRoundRect(51, 76 + yHop, 13, 10, 4, bodyColor);
}

void PetView::drawEyes(Adafruit_GFX &gfx, int leftX, int rightX, int y, const PetModel &pet)
{
  if (pet.animation().eyesClosed || pet.mood() == PetMood::Sleepy)
  {
    gfx.drawFastHLine(leftX - 6, y, 12, Config::COLOR_TEXT);
    gfx.drawFastHLine(rightX - 6, y, 12, Config::COLOR_TEXT);
    return;
  }

  gfx.fillCircle(leftX, y, 6, Config::COLOR_TEXT);
  gfx.fillCircle(rightX, y, 6, Config::COLOR_TEXT);
  gfx.fillCircle(leftX + pet.animation().eyeOffset, y + 1, 2, Config::COLOR_BG);
  gfx.fillCircle(rightX + pet.animation().eyeOffset, y + 1, 2, Config::COLOR_BG);
}

void PetView::drawMouth(Adafruit_GFX &gfx, int x, int y, PetMood mood)
{
  switch (mood)
  {
  case PetMood::Happy:
  case PetMood::Love:
    gfx.drawLine(x - 10, y, x, y + 7, Config::COLOR_TEXT);
    gfx.drawLine(x, y + 7, x + 10, y, Config::COLOR_TEXT);
    break;
  case PetMood::Sad:
  case PetMood::Sick:
  case PetMood::Hungry:
    gfx.drawLine(x - 10, y + 7, x, y, Config::COLOR_TEXT);
    gfx.drawLine(x, y, x + 10, y + 7, Config::COLOR_TEXT);
    break;
  case PetMood::Sleepy:
    gfx.drawCircle(x, y + 4, 5, Config::COLOR_TEXT);
    break;
  default:
    gfx.drawFastHLine(x - 9, y + 3, 18, Config::COLOR_TEXT);
    break;
  }
}

void PetView::drawCenteredText(const char *text, int16_t y, uint8_t size, uint16_t color)
{
  int16_t x1, y1;
  uint16_t w, h;
  _tft.setTextSize(size);
  _tft.setTextColor(color);
  _tft.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  _tft.setCursor((SCREEN_W - w) / 2, y);
  _tft.print(text);
}
