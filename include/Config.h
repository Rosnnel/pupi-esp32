#pragma once

#include <Arduino.h>
#include <Adafruit_ST7735.h>

namespace Config
{
constexpr uint8_t TFT_CS = 5;
constexpr uint8_t TFT_RST = 4;
constexpr uint8_t TFT_DC = 2;

constexpr uint8_t BTN_LEFT = 15;
constexpr uint8_t BTN_OK = 27;
constexpr uint8_t BTN_RIGHT = 26;

constexpr bool USE_ROTARY_ENCODER = true;
constexpr uint8_t ENCODER_CLK = 32;
constexpr uint8_t ENCODER_DT = 33;
constexpr int8_t ENCODER_STEPS_PER_DETENT = 4;

constexpr bool USE_BACK_BUTTON = USE_ROTARY_ENCODER;
constexpr uint8_t BTN_BACK = 25;

constexpr uint16_t COLOR_BG = ST77XX_BLACK;
constexpr uint16_t COLOR_TEXT = ST77XX_WHITE;
constexpr uint16_t COLOR_PANEL = 0x18E3;
constexpr uint16_t COLOR_FRAME = 0x4A69;
constexpr uint16_t COLOR_HUNGER = 0xFD20;
constexpr uint16_t COLOR_ENERGY = 0x07FF;
constexpr uint16_t COLOR_HAPPY = 0xFFE0;
constexpr uint16_t COLOR_CLEAN = 0x07E0;
constexpr uint16_t COLOR_LOVE = 0xF81F;
constexpr uint16_t COLOR_BAD = 0xF800;

constexpr uint16_t NEED_TICK_MS = 10000;
constexpr uint16_t RANDOM_TICK_MIN_MS = 17000;
constexpr uint16_t RANDOM_TICK_MAX_MS = 24000;
constexpr uint16_t ANIMATION_TICK_MS = 700;
constexpr uint16_t TOAST_MS = 2500;
}
