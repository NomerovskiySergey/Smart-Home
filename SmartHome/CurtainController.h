#pragma once

#include <Arduino.h>
#include <Servo.h>

class CurtainController {
 public:
  CurtainController(uint8_t servoPin, uint8_t openAngle, uint8_t closedAngle);

  void begin();
  void update(bool isBright);
  bool isOpen() const;

 private:
  Servo _servo;
  const uint8_t _servoPin;
  const uint8_t _openAngle;
  const uint8_t _closedAngle;
  bool _isOpen = false;
};
