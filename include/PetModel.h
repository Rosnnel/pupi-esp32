#pragma once

#include <Arduino.h>

enum class PetMood : uint8_t
{
  Normal,
  Happy,
  Sad,
  Sleepy,
  Hungry,
  Dirty,
  Love,
  Sick
};

enum class PetAction : uint8_t
{
  Feed,
  Play,
  Sleep,
  Clean,
  Pet,
  Count
};

struct Need
{
  const char *label;
  uint8_t value;
  uint16_t color;
};

struct PetAnimation
{
  bool eyesClosed = false;
  int8_t eyeOffset = 0;
  uint8_t bounceFrame = 0;
};

class PetModel
{
public:
  void begin(unsigned long now);
  bool tick(unsigned long now);
  bool updateAnimation(unsigned long now);
  const char *perform(PetAction action);

  PetMood mood() const;
  const char *moodLabel() const;
  unsigned long ageMinutes(unsigned long now) const;

  const Need &hunger() const;
  const Need &energy() const;
  const Need &happy() const;
  const Need &clean() const;
  const Need &love() const;
  const PetAnimation &animation() const;

private:
  Need _hunger;
  Need _energy;
  Need _happy;
  Need _clean;
  Need _love;
  PetMood _mood;
  PetAnimation _animation;
  unsigned long _birthMillis;
  unsigned long _lastNeedTick;
  unsigned long _lastRandomTick;
  unsigned long _randomTickInterval;
  unsigned long _lastAnimationTick;

  void changeNeed(Need &need, int delta);
  void updateMood();
  int averageNeeds() const;
};
