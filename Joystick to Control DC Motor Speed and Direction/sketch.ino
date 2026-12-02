
#include <Stepper.h>

int stepsPerRevolution = 2048;
int motSpeed = 10;

Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);

int buttonPin = 2;
int motorDirection = 1;

int buttonValNew;
int buttonValOld = HIGH;

int jPin = A5;
int jval;

int oldMotorSpeed = 0;

void setup() {

  Serial.begin(9600);

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(jPin, INPUT);

  myStepper.setSpeed(motSpeed);

  Serial.println("Stepper motor started");
}

void loop() {

  // Read joystick
  jval = analogRead(jPin);

  // Convert joystick value into motor speed
  motSpeed = map(jval, 0, 1023, 1, 15);

  // Update motor speed when it changes
  if (oldMotorSpeed != motSpeed) {

    oldMotorSpeed = motSpeed;

    myStepper.setSpeed(motSpeed);
  }

  // Read button
  buttonValNew = digitalRead(buttonPin);

  // Detect button press
  if (buttonValNew == LOW && buttonValOld == HIGH) {

    motorDirection = motorDirection * -1;

    delay(50);
  }

  buttonValOld = buttonValNew;

  // Move motor in selected direction
  myStepper.step(motorDirection * 10);

  // Display values
  Serial.print("Joystick: ");
  Serial.print(jval);

  Serial.print(" | Speed: ");
  Serial.print(motSpeed);

  Serial.print(" | Direction: ");
  Serial.println(motorDirection);
}
