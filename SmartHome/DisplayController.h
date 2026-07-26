#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

class DisplayController {
 public:
  DisplayController();

  void begin();
  void update(float temperatureC, float humidityPercent, bool dhtReadingValid);

 private:
  static constexpr uint8_t _chipSelectPin = 48;
  static constexpr uint8_t _dataCommandPin = 49;
  static constexpr uint8_t _resetPin = 37;
  static constexpr uint8_t _backlightPin = 4;
  static constexpr uint32_t _refreshIntervalMs = 2000;

  void drawReadings(float temperatureC, float humidityPercent);
  void drawError();

  Adafruit_ST7735 _tft;
  uint32_t _lastRefreshMs = 0;
  bool _initialized = false;
};
