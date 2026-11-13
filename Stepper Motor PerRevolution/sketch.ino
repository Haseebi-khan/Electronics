#include <Stepper.h>

int stepsPerRevolution = 2045;   // 28BYJ-48: 2048 steps per full turn
int motSpeed = 10;               
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);  // order 8,10,9,11 is intentional

int buttonPin = 2;
int motorDirection = 1;
int buttonValNew;
int buttonValOld = 1;

void setup() {
  Serial.begin(9600);
  myStepper.setSpeed(motSpeed);
  pinMode(buttonPin, INPUT);
  digitalWrite(buttonPin, HIGH); // turns on the built-in pull-up resistor
  Serial.println("Stepper running - press the button to change direction");
}

void loop() {

  myStepper.step(stepsPerRevolution);
  delay(500);
  myStepper.step(-stepsPerRevolution);
  delay(500);



  // buttonValNew = digitalRead(buttonPin);
  // if (buttonValOld == 1 && buttonValNew == 0) {   
  //   motorDirection = motorDirection * (-1);
  //   Serial.println(motorDirection == 1 ? "Direction: clockwise" : "Direction: counter-clockwise");
  // }
  // myStepper.step(motorDirection * 1);
  // buttonValOld = buttonValNew;
}
