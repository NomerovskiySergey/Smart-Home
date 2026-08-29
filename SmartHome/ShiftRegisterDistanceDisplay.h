#pragma once

#include <Arduino.h>
#include <DIYables_4Digit7Segment_74HC595.h>

class ShiftRegisterDistanceDisplay {
 public:
  ShiftRegisterDistanceDisplay(uint8_t clockPin, uint8_t latchPin,
                               uint8_t dataPin);

  void begin();
  void update(uint16_t distanceCm, bool isReadingValid);

 private:
  DIYables_4Digit7Segment_74HC595 _display;
  uint16_t _lastDistanceCm = 0;
  bool _lastReadingValid = false;
  bool _hasRendered = false;
};
