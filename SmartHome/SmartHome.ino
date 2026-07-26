#include "ClimateSensors.h"
#include "CurtainController.h"
#include "DisplayController.h"
#include "VentilationController.h"

namespace {
constexpr uint8_t kDhtPin = 23;       // P6_1
constexpr uint8_t kGasSensorPin = A14; // P6_2
constexpr uint8_t kLdrPin = A13;       // P6_3

// Based on the 592 clean-air reading after a 10-minute warm-up.
constexpr uint16_t kGasOnThreshold = 700;
constexpr uint16_t kGasOffThreshold = 650;

constexpr uint8_t kMotorEnablePin = 40;
constexpr uint8_t kVentilationMotorPinA = 7; // MOTOR1_A / P1_4
constexpr uint8_t kVentilationMotorPinB = 8; // MOTOR1_B / P1_3
constexpr uint8_t kCurtainServoPin = A7;     // P1_1

// Change this to LOW if the installed LDR module reports LOW when bright.
constexpr uint8_t kBrightLdrLevel = HIGH;
constexpr uint8_t kCurtainOpenAngle = 100;
constexpr uint8_t kCurtainClosedAngle = 0;

ClimateSensors sensors(kDhtPin, kGasSensorPin, kLdrPin, kBrightLdrLevel);
VentilationController ventilation(kMotorEnablePin, kVentilationMotorPinA,
                                 kVentilationMotorPinB, kGasOnThreshold,
                                 kGasOffThreshold);
CurtainController curtains(kCurtainServoPin, kCurtainOpenAngle,
                           kCurtainClosedAngle);
DisplayController display;
}  // namespace

void setup() {
  //Serial.begin(9600);

  sensors.begin();
  ventilation.begin();
  curtains.begin();
  display.begin();
}

void loop() {
  sensors.update();
  ventilation.update(sensors.gasReading());
  curtains.update(sensors.isBright());
  //Serial.println(sensors.gasReading());

  display.update(sensors.temperatureC(), sensors.humidityPercent(),
                 sensors.isDhtReadingValid());
}
