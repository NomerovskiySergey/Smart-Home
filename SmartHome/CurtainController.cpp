#include "CurtainController.h"

CurtainController::CurtainController(const uint8_t servoPin, const uint8_t openAngle,
                                     const uint8_t closedAngle)
    : _servoPin(servoPin),
      _openAngle(openAngle),
      _closedAngle(closedAngle) {}

void CurtainController::begin() {
  _servo.attach(_servoPin);
  _servo.write(_closedAngle);
}

void CurtainController::update(const bool isBright) {
  if (isBright != _isOpen) {
    _isOpen = isBright;
    _servo.write(_isOpen ? _openAngle : _closedAngle);
  }
}

bool CurtainController::isOpen() const { return _isOpen; }
