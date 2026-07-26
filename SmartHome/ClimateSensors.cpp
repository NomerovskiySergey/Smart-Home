#include "ClimateSensors.h"

ClimateSensors::ClimateSensors(const uint8_t dhtPin, const uint8_t gasPin,
                               const uint8_t ldrPin,
                               const uint8_t brightLdrLevel)
    : _dht(dhtPin, DHT11),
      _gasPin(gasPin),
      _ldrPin(ldrPin),
      _brightLdrLevel(brightLdrLevel) {}

void ClimateSensors::begin() {
  pinMode(_gasPin, INPUT);
  pinMode(_ldrPin, INPUT);
  _dht.begin();
}

void ClimateSensors::update() {
  const uint32_t nowMs = millis();

  if (nowMs - _lastGasSampleMs >= _gasSampleIntervalMs) {
    _lastGasSampleMs = nowMs;
    _gasSampleTotal -= _gasSamples[_nextGasSampleIndex];
    _gasSamples[_nextGasSampleIndex] = analogRead(_gasPin);
    _gasSampleTotal += _gasSamples[_nextGasSampleIndex];
    _nextGasSampleIndex = (_nextGasSampleIndex + 1) % _gasSampleCount;
  }

  if (nowMs - _lastDhtReadMs >= _dhtReadIntervalMs) {
    _lastDhtReadMs = nowMs;
    const float humidity = _dht.readHumidity();
    const float temperature = _dht.readTemperature();

    _dhtReadingValid = !isnan(humidity) && !isnan(temperature);
    if (_dhtReadingValid) {
      _humidityPercent = humidity;
      _temperatureC = temperature;
    }
  }
}

float ClimateSensors::temperatureC() const { return _temperatureC; }

float ClimateSensors::humidityPercent() const { return _humidityPercent; }

uint16_t ClimateSensors::gasReading() const {
  return static_cast<uint16_t>(_gasSampleTotal / _gasSampleCount);
}

bool ClimateSensors::isBright() const {
  return digitalRead(_ldrPin) == _brightLdrLevel;
}

bool ClimateSensors::isDhtReadingValid() const { return _dhtReadingValid; }
