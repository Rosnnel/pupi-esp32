#pragma once

#include <Arduino.h>

class Button
{
public:
  explicit Button(uint8_t pin);

  void begin();
  bool update(unsigned long now);

private:
  uint8_t _pin;
  bool _stable;
  bool _lastReading;
  unsigned long _changedAt;
};
