#include "GateController.h"

GateController::GateController(const uint8_t in1Pin, const uint8_t in2Pin,
                               const uint8_t in3Pin, const uint8_t in4Pin,
                               const long openPositionSteps,
                               const float maxSpeed,
                               const float acceleration)
    : _in1Pin(in1Pin),
      _in2Pin(in2Pin),
      _in3Pin(in3Pin),
      _in4Pin(in4Pin),
      _openPositionSteps(openPositionSteps),
      _maxSpeed(maxSpeed),
      _acceleration(acceleration),
      _stepper(AccelStepper::HALF4WIRE, _in1Pin, _in3Pin, _in2Pin, _in4Pin) {}

void GateController::begin() {
  _stepper.setCurrentPosition(0);
  _stepper.setMaxSpeed(_maxSpeed);
  _stepper.setAcceleration(_acceleration);
  _stepper.disableOutputs();
}

void GateController::update() {
  if (_stepper.run() == false) {
    _stepper.disableOutputs();
  }
}

void GateController::open() {
  if (_isTargetOpen) {
    return;
  }

  _isTargetOpen = true;
  _stepper.enableOutputs();
  _stepper.moveTo(_openPositionSteps);
}

void GateController::close() {
  if (!_isTargetOpen) {
    return;
  }

  _isTargetOpen = false;
  _stepper.enableOutputs();
  _stepper.moveTo(0);
}

bool GateController::isOpen() const {
  return _isTargetOpen && _stepper.distanceToGo() == 0;
}

bool GateController::isClosed() const {
  return !_isTargetOpen && _stepper.distanceToGo() == 0;
}

bool GateController::isMoving() const { return _stepper.distanceToGo() != 0; }
