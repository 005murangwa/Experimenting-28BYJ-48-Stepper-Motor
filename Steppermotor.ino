#include <Stepper.h>

// 28BYJ-48 stepper motor specs
const float stepsPerRevolution = 2038.0;  // correct gear ratio

// ULN2003 driver pins
const int in1Pin = 8;
const int in2Pin = 9;
const int in3Pin = 10;
const int in4Pin = 11;

// Create Stepper object
Stepper myStepper(stepsPerRevolution, in1Pin, in3Pin, in2Pin, in4Pin);

// Function to rotate motor by degrees
void rotateDegrees(float degrees) {
  int stepsToMove = (degrees / 360.0) * stepsPerRevolution;
  Serial.print("Rotating ");
  Serial.print(degrees);
  Serial.print(" degrees (");
  Serial.print(stepsToMove);
  Serial.println(" steps)");
  myStepper.step(stepsToMove);
}

void setup() {
  myStepper.setSpeed(10); // RPM, adjust speed as needed
  Serial.begin(9600);
  Serial.println("Stepper ready!");
  Serial.println("Enter degrees (positive = CW, negative = CCW):");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n'); // read until newline
    input.trim(); // remove spaces
    if (input.length() > 0) {
      float angle = input.toFloat(); // convert to number
      rotateDegrees(angle);
    }
  }
}
