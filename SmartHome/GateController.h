#pragma once

#include <AccelStepper.h>
#include <Arduino.h>

class GateController {
 public:
  GateController(uint8_t in1Pin, uint8_t in2Pin, uint8_t in3Pin,
                 uint8_t in4Pin, long openPositionSteps, float maxSpeed,
                 float acceleration);

  void begin();
  void update();
  void open();
  void close();
  bool isOpen() const;
  bool isClosed() const;
  bool isMoving() const;

 private:
  const uint8_t _in1Pin;
  const uint8_t _in2Pin;
  const uint8_t _in3Pin;
  const uint8_t _in4Pin;
  const long _openPositionSteps;
  const float _maxSpeed;
  const float _acceleration;
  AccelStepper _stepper;
  bool _isTargetOpen = false;
};
