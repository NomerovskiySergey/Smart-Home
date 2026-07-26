#include "DisplayController.h"

DisplayController::DisplayController()
    : _tft(_chipSelectPin, _dataCommandPin, _resetPin) {}

void DisplayController::begin() {
  pinMode(_backlightPin, OUTPUT);
  digitalWrite(_backlightPin, HIGH);
  _tft.initR(INITR_BLACKTAB);
  _tft.setRotation(1);
  _tft.fillScreen(ST77XX_BLACK);
  _initialized = true;
}

void DisplayController::update(const float temperatureC, const float humidityPercent,
                               const bool dhtReadingValid) {
  const uint32_t nowMs = millis();
  if (!_initialized || nowMs - _lastRefreshMs < _refreshIntervalMs) {
    return;
  }
  _lastRefreshMs = nowMs;

  if (dhtReadingValid) {
    drawReadings(temperatureC, humidityPercent);
  } else {
    drawError();
  }
}

void DisplayController::drawReadings(const float temperatureC,
                                     const float humidityPercent) {
  char temperatureText[12];
  char humidityText[12];
  dtostrf(temperatureC, 0, 1, temperatureText);
  dtostrf(humidityPercent, 0, 1, humidityText);

  _tft.fillScreen(ST77XX_BLACK);
  _tft.setTextColor(ST77XX_WHITE);
  _tft.setTextSize(2);
  _tft.setCursor(8, 14);
  _tft.print(F("Smart Home"));
  _tft.setCursor(8, 54);
  _tft.print(F("Temp: "));
  _tft.print(temperatureText);
  _tft.print(F(" C"));
  _tft.setCursor(8, 84);
  _tft.print(F("Hum:  "));
  _tft.print(humidityText);
  _tft.print(F(" %"));
}

void DisplayController::drawError() {
  _tft.fillScreen(ST77XX_BLACK);
  _tft.setTextColor(ST77XX_RED);
  _tft.setTextSize(2);
  _tft.setCursor(8, 36);
  _tft.print(F("DHT11 read"));
  _tft.setCursor(8, 62);
  _tft.print(F("error"));
}
