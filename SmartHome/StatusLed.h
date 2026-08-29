#pragma once

#include <Arduino.h>

class StatusLed {
 public:
  explicit StatusLed(uint8_t pin);

  void begin();
  void setOn(bool isOn);
  bool isOn() const;

 private:
  const uint8_t _pin;
  bool _isOn = false;
};
