#pragma once

#include <Arduino.h>

class KeypadController {
 public:
  KeypadController(uint8_t row1Pin, uint8_t row2Pin, uint8_t row3Pin,
                   uint8_t row4Pin, uint8_t column1Pin, uint8_t column2Pin,
                   uint8_t column3Pin, uint8_t column4Pin);

  void begin();
  void update();
  char takePressedKey();

 private:
  static constexpr uint8_t _rowCount = 4;
  static constexpr uint8_t _columnCount = 4;
  static constexpr uint32_t _debounceIntervalMs = 25;

  char scanKey();

  const uint8_t _rowPins[_rowCount];
  const uint8_t _columnPins[_columnCount];
  char _candidateKey = '\0';
  char _stableKey = '\0';
  char _pendingKey = '\0';
  uint32_t _candidateChangedMs = 0;
};
