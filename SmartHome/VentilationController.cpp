#include "VentilationController.h"

VentilationController::VentilationController(const uint8_t enablePin,
                                             const uint8_t motorPinA,
                                             const uint8_t motorPinB,
                                             const uint16_t onThreshold,
                                             const uint16_t offThreshold)
    : _enablePin(enablePin),
      _motorPinA(motorPinA),
      _motorPinB(motorPinB),
      _onThreshold(onThreshold),
      _offThreshold(offThreshold) {}

void VentilationController::begin() {
  pinMode(_enablePin, OUTPUT);
  pinMode(_motorPinA, OUTPUT);
  pinMode(_motorPinB, OUTPUT);
  setRunning(false);
}

void VentilationController::update(const uint16_t gasReading) {
  if (!_running && gasReading >= _onThreshold) {
    setRunning(true);
  } else if (_running && gasReading <= _offThreshold) {
    setRunning(false);
  }
}

bool VentilationController::isRunning() const { return _running; }

void VentilationController::setRunning(const bool running) {
  _running = running;
  digitalWrite(_enablePin, running ? HIGH : LOW);
  digitalWrite(_motorPinA, running ? HIGH : LOW);
  digitalWrite(_motorPinB, LOW);
}
