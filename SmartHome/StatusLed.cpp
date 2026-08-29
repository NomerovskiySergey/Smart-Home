#include "StatusLed.h"

StatusLed::StatusLed(const uint8_t pin) : _pin(pin) {}

void StatusLed::begin() {
  pinMode(_pin, OUTPUT);
  setOn(false);
}

void StatusLed::setOn(const bool isOn) {
  _isOn = isOn;
  digitalWrite(_pin, isOn ? HIGH : LOW);
}

bool StatusLed::isOn() const { return _isOn; }
