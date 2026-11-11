#include <Stepper.h>

int stepsPerRevolution = 2048;   // 28BYJ-48: 2048 steps per full turn
int motSpeed = 10;               // rpm (keep it low, these motors are slow)
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);  // order 8,10,9,11 is intentional

int buttonPin = 2;
int motorDirection = 1;          // 1 = clockwise, -1 = counter-clockwise
int buttonValNew;
int buttonValOld = 1;            // 1 = not pressed

void setup() {
  Serial.begin(9600);
  myStepper.setSpeed(motSpeed);
  pinMode(buttonPin, INPUT);
  digitalWrite(buttonPin, HIGH); // turns on the built-in pull-up resistor
  Serial.println("Stepper running - press the button to change direction");
}

void loop() {
  buttonValNew = digitalRead(buttonPin);
  if (buttonValOld == 1 && buttonValNew == 0) {   // button was just pressed
    motorDirection = motorDirection * (-1);
    Serial.println(motorDirection == 1 ? "Direction: clockwise" : "Direction: counter-clockwise");
  }
  myStepper.step(motorDirection * 1);             // one step at a time
  buttonValOld = buttonValNew;
}
