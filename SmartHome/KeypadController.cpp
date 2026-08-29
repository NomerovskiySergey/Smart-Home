#include "KeypadController.h"

namespace {
constexpr char kKeyMap[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'},
};
}  // namespace

KeypadController::KeypadController(const uint8_t row1Pin, const uint8_t row2Pin,
                                   const uint8_t row3Pin,
                                   const uint8_t row4Pin,
                                   const uint8_t column1Pin,
                                   const uint8_t column2Pin,
                                   const uint8_t column3Pin,
                                   const uint8_t column4Pin)
    : _rowPins{row1Pin, row2Pin, row3Pin, row4Pin},
      _columnPins{column1Pin, column2Pin, column3Pin, column4Pin} {}

void KeypadController::begin() {
  for (const uint8_t rowPin : _rowPins) {
    pinMode(rowPin, INPUT);
  }

  for (const uint8_t columnPin : _columnPins) {
    pinMode(columnPin, INPUT_PULLUP);
  }
}

void KeypadController::update() {
  const char scannedKey = scanKey();
  const uint32_t nowMs = millis();

  if (scannedKey != _candidateKey) {
    _candidateKey = scannedKey;
    _candidateChangedMs = nowMs;
    return;
  }

  if (nowMs - _candidateChangedMs < _debounceIntervalMs ||
      scannedKey == _stableKey) {
    return;
  }

  _stableKey = scannedKey;
  if (_stableKey != '\0') {
    _pendingKey = _stableKey;
  }
}

char KeypadController::takePressedKey() {
  const char pressedKey = _pendingKey;
  _pendingKey = '\0';
  return pressedKey;
}

char KeypadController::scanKey() {
  for (uint8_t rowIndex = 0; rowIndex < _rowCount; ++rowIndex) {
    const uint8_t rowPin = _rowPins[rowIndex];
    pinMode(rowPin, OUTPUT);
    digitalWrite(rowPin, LOW);

    for (uint8_t columnIndex = 0; columnIndex < _columnCount;
         ++columnIndex) {
      if (digitalRead(_columnPins[columnIndex]) == LOW) {
        pinMode(rowPin, INPUT);
        return kKeyMap[rowIndex][columnIndex];
      }
    }

    pinMode(rowPin, INPUT);
  }

  return '\0';
}
