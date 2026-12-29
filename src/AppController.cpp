#include "AppController.h"
#include "Config.h"

namespace
{
constexpr const char *ACTIONS[] = {
    "Comer", "Jugar", "Dormir", "Limpiar", "Carino", "Mensaje", "Volver"};

constexpr const char *MESSAGES[] = {
    "Hola, soy Pupi",
    "Hora de jugar",
    "Una siesta?",
    "Buen trabajo!"};

constexpr uint8_t MESSAGE_INDEX = static_cast<uint8_t>(PetAction::Count);
constexpr uint8_t BACK_INDEX = MESSAGE_INDEX + 1;
constexpr uint8_t ACTION_COUNT = sizeof(ACTIONS) / sizeof(ACTIONS[0]);
constexpr uint8_t MESSAGE_COUNT = sizeof(MESSAGES) / sizeof(MESSAGES[0]);
static_assert(ACTION_COUNT == BACK_INDEX + 1, "El menu debe incluir Mensaje y Volver");

uint8_t ARDUINO_ISR_ATTR encoderState()
{
  return (digitalRead(Config::ENCODER_CLK) << 1) | digitalRead(Config::ENCODER_DT);
}

uint8_t stepIndex(uint8_t index, uint8_t count, bool backwards)
{
  return (index + (backwards ? count - 1 : 1)) % count;
}
}

AppController::AppController(Adafruit_ST7735 &display)
    : _left(Config::BTN_LEFT),
      _ok(Config::BTN_OK),
      _right(Config::BTN_RIGHT),
      _back(Config::BTN_BACK),
      _view(display)
{
}

void AppController::begin()
{
  Serial.begin(115200);
  randomSeed(micros());

  if (Config::USE_ROTARY_ENCODER)
  {
    pinMode(Config::ENCODER_CLK, INPUT_PULLUP);
    pinMode(Config::ENCODER_DT, INPUT_PULLUP);
    _encoderState = encoderState();
    attachInterruptArg(Config::ENCODER_CLK, encoderChanged, this, CHANGE);
    attachInterruptArg(Config::ENCODER_DT, encoderChanged, this, CHANGE);
  }
  else
  {
    _left.begin();
    _right.begin();
  }
  _ok.begin();
  if (Config::USE_BACK_BUTTON)
  {
    _back.begin();
  }

  _view.begin();
  const unsigned long now = millis();
  _pet.begin(now);
  _toast = "Hola!";
  _lastToastAt = now;
  drawCurrentScreen(now);
}

void AppController::loop()
{
  const unsigned long now = millis();
  const bool needsChanged = _pet.tick(now);
  bool redraw = handleButtons(now);

  if (_screen == ScreenMode::Home)
  {
    const bool animationChanged = _pet.updateAnimation(now);
    if (_toast != nullptr && now - _lastToastAt >= Config::TOAST_MS)
    {
      _toast = nullptr;
      redraw = true;
    }
    redraw = redraw || needsChanged || animationChanged;
  }

  if (redraw)
  {
    drawCurrentScreen(now);
  }
}

void ARDUINO_ISR_ATTR AppController::encoderChanged(void *context)
{
  auto &app = *static_cast<AppController *>(context);
  // Transiciones de cuadratura. El rebote hacia el estado anterior resta el paso.
  static const DRAM_ATTR int8_t transitions[4][4] = {
      {0, 1, -1, 0}, {-1, 0, 0, 1}, {1, 0, 0, -1}, {0, -1, 1, 0}};
  portENTER_CRITICAL_ISR(&app._encoderMux);
  const uint8_t state = encoderState();
  const uint8_t previous = app._encoderState;
  app._encoderState = state;
  if ((previous ^ state) == 3)
  {
    app._encoderSteps = 0;
  }
  else
  {
    app._encoderSteps += transitions[previous][state];
    if (app._encoderSteps == Config::ENCODER_STEPS_PER_DETENT ||
        app._encoderSteps == -Config::ENCODER_STEPS_PER_DETENT)
    {
      const int8_t direction = app._encoderSteps > 0 ? 1 : -1;
      const int8_t pending = app._encoderTurns + direction;
      if (pending >= -32 && pending <= 32)
      {
        app._encoderTurns = pending;
      }
      app._encoderSteps = 0;
    }
  }
  portEXIT_CRITICAL_ISR(&app._encoderMux);
}

int8_t AppController::readEncoder()
{
  portENTER_CRITICAL(&_encoderMux);
  const int8_t direction = (_encoderTurns > 0) - (_encoderTurns < 0);
  _encoderTurns -= direction;
  portEXIT_CRITICAL(&_encoderMux);
  return direction;
}

bool AppController::handleButtons(unsigned long now)
{
  const int8_t turn = Config::USE_ROTARY_ENCODER ? readEncoder() : 0;
  const bool left = Config::USE_ROTARY_ENCODER ? turn < 0 : _left.update(now);
  const bool right = Config::USE_ROTARY_ENCODER ? turn > 0 : _right.update(now);
  const bool ok = _ok.update(now);
  const bool back = Config::USE_BACK_BUTTON && _back.update(now);

  if (back)
  {
    if (_screen == ScreenMode::Home)
    {
      return false;
    }
    _screen = ScreenMode::Home;
    return true;
  }
  if (!left && !right && !ok)
  {
    return false;
  }

  switch (_screen)
  {
  case ScreenMode::Home:
    if (left)
    {
      // Conserva el acceso desde Inicio a la acción anterior, sin incluir Volver.
      _actionIndex = stepIndex(_actionIndex, BACK_INDEX, true);
    }
    _screen = ScreenMode::Actions;
    break;

  case ScreenMode::Actions:
    if (left || right)
    {
      _actionIndex = stepIndex(_actionIndex, ACTION_COUNT, left);
    }
    else if (_actionIndex == MESSAGE_INDEX)
    {
      openMessage();
    }
    else if (_actionIndex == BACK_INDEX)
    {
      _actionIndex = 0;
      _screen = ScreenMode::Home;
    }
    else
    {
      _toast = _pet.perform(static_cast<PetAction>(_actionIndex));
      _lastToastAt = now;
      _screen = ScreenMode::Home;
    }
    break;

  case ScreenMode::Message:
    if (left || right)
    {
      _messageIndex = stepIndex(_messageIndex, MESSAGE_COUNT, left);
    }
    else
    {
      _screen = ScreenMode::Home;
    }
    break;

  case ScreenMode::None:
    return false;
  }

  return true;
}

void AppController::openMessage()
{
  _messageIndex = random(MESSAGE_COUNT);
  _screen = ScreenMode::Message;
}

void AppController::drawCurrentScreen(unsigned long now)
{
  switch (_screen)
  {
  case ScreenMode::Home:
    _view.drawHome(_pet, _pet.ageMinutes(now), _toast);
    break;
  case ScreenMode::Actions:
    _view.drawActions(_actionIndex, ACTIONS, ACTION_COUNT);
    break;
  case ScreenMode::Message:
    _view.drawMessage(MESSAGES[_messageIndex]);
    break;
  case ScreenMode::None:
    break;
  }
}
