#include "ShiftRegisterDistanceDisplay.h"

ShiftRegisterDistanceDisplay::ShiftRegisterDistanceDisplay(
    const uint8_t clockPin, const uint8_t latchPin, const uint8_t dataPin)
    : _display(clockPin, latchPin, dataPin) {}

void ShiftRegisterDistanceDisplay::begin() {
  _display.begin();
  _display.print("----");
}

void ShiftRegisterDistanceDisplay::update(const uint16_t distanceCm,
                                          const bool isReadingValid) {
  // The 74HC595 display is multiplexed, so this must run on every loop pass.
  _display.loop();

  if (_hasRendered && distanceCm == _lastDistanceCm &&
      isReadingValid == _lastReadingValid) {
    return;
  }

  _hasRendered = true;
  _lastDistanceCm = distanceCm;
  _lastReadingValid = isReadingValid;

  if (isReadingValid) {
    _display.print(static_cast<int>(distanceCm));
  } else {
    _display.print("----");
  }
}
