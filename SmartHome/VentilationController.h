#pragma once

#include <Arduino.h>

class VentilationController {
 public:
  VentilationController(uint8_t enablePin, uint8_t motorPinA, uint8_t motorPinB,
                        uint16_t onThreshold, uint16_t offThreshold);

  void begin();
  void update(uint16_t gasReading);
  bool isRunning() const;

 private:
  void setRunning(bool running);

  const uint8_t _enablePin;
  const uint8_t _motorPinA;
  const uint8_t _motorPinB;
  const uint16_t _onThreshold;
  const uint16_t _offThreshold;
  bool _running = false;
};
