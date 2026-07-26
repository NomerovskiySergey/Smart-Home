#pragma once

#include <Arduino.h>
#include <DHT.h>

class ClimateSensors {
 public:
  ClimateSensors(uint8_t dhtPin, uint8_t gasPin, uint8_t ldrPin,
                 uint8_t brightLdrLevel);

  void begin();
  void update();

  float temperatureC() const;
  float humidityPercent() const;
  uint16_t gasReading() const;
  bool isBright() const;
  bool isDhtReadingValid() const;

 private:
  static constexpr uint8_t _gasSampleCount = 8;
  static constexpr uint32_t _gasSampleIntervalMs = 100;
  static constexpr uint32_t _dhtReadIntervalMs = 5000;

  DHT _dht;
  const uint8_t _gasPin;
  const uint8_t _ldrPin;
  const uint8_t _brightLdrLevel;
  uint16_t _gasSamples[_gasSampleCount]{};
  uint8_t _nextGasSampleIndex = 0;
  uint32_t _gasSampleTotal = 0;
  uint32_t _lastGasSampleMs = 0;
  uint32_t _lastDhtReadMs = 0;
  float _temperatureC = NAN;
  float _humidityPercent = NAN;
  bool _dhtReadingValid = false;
};
