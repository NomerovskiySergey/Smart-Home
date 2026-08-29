#include "ClimateSensors.h"
#include "CurtainController.h"
#include "DisplayController.h"
#include "GateController.h"
#include "ShiftRegisterDistanceDisplay.h"
#include "StatusLed.h"
#include "UltrasonicSensor.h"
#include "VentilationController.h"

namespace {
constexpr uint8_t kDhtPin = 23;         // P6_1
constexpr uint8_t kGasSensorPin = A14;  // P6_2
constexpr uint8_t kLdrPin = A13;        // P6_3

// Based on the 592 clean-air reading after a 10-minute warm-up.
constexpr uint16_t kGasOnThreshold = 700;
constexpr uint16_t kGasOffThreshold = 650;

constexpr uint8_t kMotorEnablePin = 40;
constexpr uint8_t kVentilationMotorPinA = 7;  // MOTOR1_A / P1_4
constexpr uint8_t kVentilationMotorPinB = 8;  // MOTOR1_B / P1_3
constexpr uint8_t kCurtainServoPin = A7;      // P1_1

// Change this to LOW if the installed LDR module reports LOW when bright.
constexpr uint8_t kBrightLdrLevel = HIGH;
constexpr uint8_t kCurtainOpenAngle = 100;
constexpr uint8_t kCurtainClosedAngle = 0;

constexpr uint8_t kDistanceDisplayClockPin = 21;  // P9_1 / SCLK
constexpr uint8_t kDistanceDisplayLatchPin = 9;   // P7_4 / RCLK
constexpr uint8_t kDistanceDisplayDataPin = 20;   // P9_2 / DIO
constexpr uint8_t kUltrasonicTriggerPin = 19;     // P9_3
constexpr uint8_t kUltrasonicEchoPin = 10;        // P9_4
constexpr uint8_t kGateOpenDistanceCm = 30;
constexpr uint8_t kGateCloseDistanceCm = 35;

constexpr uint8_t kStepperIn1Pin = A10;  // P2_1
constexpr uint8_t kStepperIn2Pin = A9;   // P2_2
constexpr uint8_t kStepperIn3Pin = 42;   // P2_3
constexpr uint8_t kStepperIn4Pin = A8;   // P2_4
// Assumes the gate starts physically closed. Tune after installing the mechanism.
constexpr long kGateOpenPositionSteps = -1024;
constexpr float kGateMaxSpeed = 600.0F;
constexpr float kGateAcceleration = 300.0F;

constexpr uint8_t kRedLedPin = 25;  // P3_2

ClimateSensors sensors(kDhtPin, kGasSensorPin, kLdrPin, kBrightLdrLevel);
VentilationController ventilation(kMotorEnablePin, kVentilationMotorPinA,
                                  kVentilationMotorPinB, kGasOnThreshold,
                                  kGasOffThreshold);
CurtainController curtains(kCurtainServoPin, kCurtainOpenAngle,
                           kCurtainClosedAngle);
DisplayController display;
UltrasonicSensor ultrasonic(kUltrasonicTriggerPin, kUltrasonicEchoPin);
ShiftRegisterDistanceDisplay distanceDisplay(
  kDistanceDisplayClockPin, kDistanceDisplayLatchPin,
  kDistanceDisplayDataPin);
GateController gate(kStepperIn1Pin, kStepperIn2Pin, kStepperIn3Pin,
                    kStepperIn4Pin, kGateOpenPositionSteps, kGateMaxSpeed,
                    kGateAcceleration);
StatusLed obstacleLed(kRedLedPin);
}  // namespace

void setup() {
  Serial.begin(9600);

  sensors.begin();
  // ventilation.begin();
  // curtains.begin();
  display.begin();
  ultrasonic.begin();
  distanceDisplay.begin();
  gate.begin();
  obstacleLed.begin();
}

void loop() {
  sensors.update();
  //ventilation.update(sensors.gasReading());
  //curtains.update(sensors.isBright());

  // display.update(sensors.temperatureC(), sensors.humidityPercent(),
  //                sensors.isDhtReadingValid());

  ultrasonic.update();

  distanceDisplay.update(
    ultrasonic.distanceCm(),
    ultrasonic.isReadingValid());

    display.update(ultrasonic.distanceCm(), sensors.humidityPercent(), ultrasonic.isReadingValid());


  if (ultrasonic.isReadingValid()) {
    if (ultrasonic.distanceCm() <= kGateOpenDistanceCm) {
      gate.open();
      obstacleLed.setOn(true);
    } else if (ultrasonic.distanceCm() >= kGateCloseDistanceCm) {
      gate.close();
      obstacleLed.setOn(false);
    }
  }
  gate.update();
}
