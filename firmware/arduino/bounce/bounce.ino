// AccelStepper "Bounce" example, adapted to the CNC Shield.
//
// Proven library example: https://www.airspayce.com/mikem/arduino/AccelStepper/
// The only changes from the upstream Bounce example are the pins and three
// motors instead of two.
//
// X: STEP D2, DIR D5
// Y: STEP D3, DIR D6
// Z: STEP D4, DIR D7
// EN: D8 (active LOW)

#include <AccelStepper.h>

AccelStepper stepperX(AccelStepper::DRIVER, 2, 5);
AccelStepper stepperY(AccelStepper::DRIVER, 3, 6);
AccelStepper stepperZ(AccelStepper::DRIVER, 4, 7);

const int EN = 8;

void setup() {
  pinMode(EN, OUTPUT);
  digitalWrite(EN, LOW);          // enable drivers

  stepperX.setMaxSpeed(1000.0);
  stepperX.setAcceleration(500.0);
  stepperX.moveTo(1600);          // 20 mm at 80 steps/mm

  stepperY.setMaxSpeed(1000.0);
  stepperY.setAcceleration(500.0);
  stepperY.moveTo(1600);

  stepperZ.setMaxSpeed(1000.0);
  stepperZ.setAcceleration(500.0);
  stepperZ.moveTo(1600);

  Serial.begin(115200);
  Serial.println("AccelStepper Bounce: 20 mm each way, 12.5 mm/s, 500 mm/s^2");
}

void loop() {
  // bounce when the move completes
  if (stepperX.distanceToGo() == 0) stepperX.moveTo(-stepperX.currentPosition());
  if (stepperY.distanceToGo() == 0) stepperY.moveTo(-stepperY.currentPosition());
  if (stepperZ.distanceToGo() == 0) stepperZ.moveTo(-stepperZ.currentPosition());

  stepperX.run();
  stepperY.run();
  stepperZ.run();
}
