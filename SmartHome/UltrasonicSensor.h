#pragma once

#include <Arduino.h>

class UltrasonicSensor {
 public:
  UltrasonicSensor(uint8_t triggerPin, uint8_t echoPin);

  void begin();
  void update();

  uint16_t distanceCm() const;
  bool isReadingValid() const;

 private:
  enum class State : uint8_t {
    Idle,
    TriggerLow,
    TriggerHigh,
    WaitForEchoStart,
    WaitForEchoEnd,
  };

  static constexpr uint32_t _measurementIntervalMs = 100;
  static constexpr uint32_t _triggerLowTimeUs = 2;
  static constexpr uint32_t _triggerHighTimeUs = 10;
  static constexpr uint32_t _echoTimeoutUs = 30000;
  static constexpr uint8_t _microsecondsPerCentimeter = 58;

  void completeMeasurement(uint32_t nowMs, uint32_t echoDurationUs,
                           bool isValid);

  const uint8_t _triggerPin;
  const uint8_t _echoPin;
  State _state = State::Idle;
  uint32_t _lastMeasurementMs = 0;
  uint32_t _stateStartedUs = 0;
  uint32_t _echoStartedUs = 0;
  uint16_t _distanceCm = 0;
  bool _isReadingValid = false;
};
