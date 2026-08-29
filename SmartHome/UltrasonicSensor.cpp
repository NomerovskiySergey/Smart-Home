#include "UltrasonicSensor.h"

UltrasonicSensor::UltrasonicSensor(const uint8_t triggerPin,
                                   const uint8_t echoPin)
    : _triggerPin(triggerPin), _echoPin(echoPin) {}

void UltrasonicSensor::begin() {
  pinMode(_triggerPin, OUTPUT);
  pinMode(_echoPin, INPUT);
  digitalWrite(_triggerPin, LOW);
  _lastMeasurementMs = millis() - _measurementIntervalMs;
}

void UltrasonicSensor::update() {
  const uint32_t nowMs = millis();
  const uint32_t nowUs = micros();

  switch (_state) {
    case State::Idle:
      if (nowMs - _lastMeasurementMs >= _measurementIntervalMs) {
        digitalWrite(_triggerPin, LOW);
        _stateStartedUs = nowUs;
        _state = State::TriggerLow;
      }
      break;

    case State::TriggerLow:
      if (nowUs - _stateStartedUs >= _triggerLowTimeUs) {
        digitalWrite(_triggerPin, HIGH);
        _stateStartedUs = nowUs;
        _state = State::TriggerHigh;
      }
      break;

    case State::TriggerHigh:
      if (nowUs - _stateStartedUs >= _triggerHighTimeUs) {
        digitalWrite(_triggerPin, LOW);
        _stateStartedUs = nowUs;
        _state = State::WaitForEchoStart;
      }
      break;

    case State::WaitForEchoStart:
      if (digitalRead(_echoPin) == HIGH) {
        _echoStartedUs = nowUs;
        _state = State::WaitForEchoEnd;
      } else if (nowUs - _stateStartedUs >= _echoTimeoutUs) {
        completeMeasurement(nowMs, 0, false);
      }
      break;

    case State::WaitForEchoEnd:
      if (digitalRead(_echoPin) == LOW) {
        completeMeasurement(nowMs, nowUs - _echoStartedUs, true);
      } else if (nowUs - _echoStartedUs >= _echoTimeoutUs) {
        completeMeasurement(nowMs, 0, false);
      }
      break;
  }
}

uint16_t UltrasonicSensor::distanceCm() const { return _distanceCm; }

bool UltrasonicSensor::isReadingValid() const { return _isReadingValid; }

void UltrasonicSensor::completeMeasurement(const uint32_t nowMs,
                                           const uint32_t echoDurationUs,
                                           const bool isValid) {
  _lastMeasurementMs = nowMs;
  _isReadingValid = isValid;
  if (isValid) {
    _distanceCm = echoDurationUs / _microsecondsPerCentimeter;
  }
  _state = State::Idle;
}
