#include "Button.h"

namespace
{
constexpr unsigned long DEBOUNCE_MS = 28;
}

Button::Button(uint8_t pin)
    : _pin(pin), _stable(HIGH), _lastReading(HIGH), _changedAt(0)
{
}

void Button::begin()
{
  pinMode(_pin, INPUT_PULLUP);
  _stable = digitalRead(_pin);
  _lastReading = _stable;
}

bool Button::update(unsigned long now)
{
  const bool reading = digitalRead(_pin);
  if (reading != _lastReading)
  {
    _changedAt = now;
    _lastReading = reading;
  }

  if (reading == _stable || now - _changedAt < DEBOUNCE_MS)
  {
    return false;
  }
  _stable = reading;
  return _stable == LOW;
}
