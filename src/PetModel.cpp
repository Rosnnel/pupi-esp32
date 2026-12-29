#include "PetModel.h"
#include "Config.h"

void PetModel::begin(unsigned long now)
{
  _hunger = {"HAM", 82, Config::COLOR_HUNGER};
  _energy = {"ENE", 78, Config::COLOR_ENERGY};
  _happy = {"FEL", 74, Config::COLOR_HAPPY};
  _clean = {"LIM", 86, Config::COLOR_CLEAN};
  _love = {"CAR", 68, Config::COLOR_LOVE};
  _animation = {};
  _birthMillis = now;
  _lastNeedTick = now;
  _lastRandomTick = now;
  _randomTickInterval = random(Config::RANDOM_TICK_MIN_MS, Config::RANDOM_TICK_MAX_MS);
  _lastAnimationTick = now;
  updateMood();
}

bool PetModel::tick(unsigned long now)
{
  const bool needsDue = now - _lastNeedTick >= Config::NEED_TICK_MS;
  const bool randomDue = now - _lastRandomTick >= _randomTickInterval;
  if (!needsDue && !randomDue)
  {
    return false;
  }

  if (needsDue)
  {
    _lastNeedTick = now;
    changeNeed(_hunger, -2);
    changeNeed(_energy, -1);
    changeNeed(_happy, -1);
    changeNeed(_clean, -1);
    changeNeed(_love, -1);

    if (_hunger.value < 35)
      changeNeed(_happy, -2);
    if (_energy.value < 30)
      changeNeed(_happy, -1);
    if (_clean.value < 30)
      changeNeed(_love, -1);
  }

  if (randomDue)
  {
    _lastRandomTick = now;
    _randomTickInterval = random(Config::RANDOM_TICK_MIN_MS, Config::RANDOM_TICK_MAX_MS);
    changeNeed(_happy, random(-3, 4));
    changeNeed(_love, random(-2, 3));
  }

  updateMood();
  return true;
}

bool PetModel::updateAnimation(unsigned long now)
{
  if (now - _lastAnimationTick < Config::ANIMATION_TICK_MS)
  {
    return false;
  }

  _lastAnimationTick = now;
  _animation.bounceFrame = (_animation.bounceFrame + 1) % 4;
  _animation.eyesClosed = random(0, 8) == 0;
  _animation.eyeOffset = random(-2, 3);
  return true;
}

const char *PetModel::perform(PetAction action)
{
  switch (action)
  {
  case PetAction::Feed:
    changeNeed(_hunger, 22);
    changeNeed(_energy, -3);
    changeNeed(_clean, -4);
    updateMood();
    return "Comio rico";

  case PetAction::Play:
    changeNeed(_happy, 22);
    changeNeed(_love, 9);
    changeNeed(_energy, -12);
    changeNeed(_hunger, -8);
    updateMood();
    return "A jugar!";

  case PetAction::Sleep:
    changeNeed(_energy, 28);
    changeNeed(_happy, 5);
    changeNeed(_hunger, -5);
    updateMood();
    return "Descanso";

  case PetAction::Clean:
    changeNeed(_clean, 30);
    changeNeed(_happy, -2);
    updateMood();
    return "Limpio";

  case PetAction::Pet:
    changeNeed(_love, 24);
    changeNeed(_happy, 12);
    updateMood();
    return "Carino!";

  case PetAction::Count:
    break;
  }

  return "";
}

PetMood PetModel::mood() const
{
  return _mood;
}

const char *PetModel::moodLabel() const
{
  switch (_mood)
  {
  case PetMood::Happy:
    return "Feliz";
  case PetMood::Sad:
    return "Triste";
  case PetMood::Sleepy:
    return "Sueno";
  case PetMood::Hungry:
    return "Hambre";
  case PetMood::Dirty:
    return "Sucio";
  case PetMood::Love:
    return "Amor";
  case PetMood::Sick:
    return "Malito";
  default:
    return "Normal";
  }
}

unsigned long PetModel::ageMinutes(unsigned long now) const
{
  return (now - _birthMillis) / 60000;
}

int PetModel::averageNeeds() const
{
  return (_hunger.value + _energy.value + _happy.value + _clean.value + _love.value) / 5;
}

const Need &PetModel::hunger() const { return _hunger; }
const Need &PetModel::energy() const { return _energy; }
const Need &PetModel::happy() const { return _happy; }
const Need &PetModel::clean() const { return _clean; }
const Need &PetModel::love() const { return _love; }
const PetAnimation &PetModel::animation() const { return _animation; }

void PetModel::changeNeed(Need &need, int delta)
{
  int nextValue = static_cast<int>(need.value) + delta;
  need.value = constrain(nextValue, 0, 100);
}

void PetModel::updateMood()
{
  if (_hunger.value < 18 || _clean.value < 14)
    _mood = PetMood::Sick;
  else if (_hunger.value < 28)
    _mood = PetMood::Hungry;
  else if (_energy.value < 25)
    _mood = PetMood::Sleepy;
  else if (_clean.value < 30)
    _mood = PetMood::Dirty;
  else if (_happy.value < 25 || _love.value < 22)
    _mood = PetMood::Sad;
  else if (_love.value > 88 && _happy.value > 78)
    _mood = PetMood::Love;
  else if (averageNeeds() > 74)
    _mood = PetMood::Happy;
  else
    _mood = PetMood::Normal;
}
