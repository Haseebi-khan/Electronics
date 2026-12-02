#include <Stepper.h>

int stepsPerRevolution = 2048;
int motSpeed = 10; // Starting speed in RPM (1 to 15)

// IN1=8, IN3=9, IN2=10, IN4=11
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);

// Pins based on your Wokwi JSON
int dirButtonPin = 2;   // Joystick SEL button (Direction toggle)
int upButtonPin = 7;    // btn1 ("UP" - Increase speed)
int downButtonPin = 4;  // btn2 ("Down" - Decrease speed)

int motorDirection = 1; // 1 = CW, -1 = CCW

// Button state tracking for edge detection
int dirBtnNew, dirBtnOld = HIGH;
int upBtnNew, upBtnOld = HIGH;
int downBtnNew, downBtnOld = HIGH;

int oldMotorSpeed = 0;

void setup() {
  Serial.begin(9600);

  pinMode(dirButtonPin, INPUT_PULLUP);
  pinMode(upButtonPin, INPUT_PULLUP);
  pinMode(downButtonPin, INPUT_PULLUP);

  myStepper.setSpeed(motSpeed);
  Serial.println("Stepper motor started");
}

void loop() {
  // 1. Read all buttons (LOW = Pressed because of INPUT_PULLUP)
  dirBtnNew = digitalRead(dirButtonPin);
  upBtnNew = digitalRead(upButtonPin);
  downBtnNew = digitalRead(downButtonPin);

  // 2. Speed UP Button (Pin 7)
  if (upBtnNew == LOW && upBtnOld == HIGH) {
    motSpeed = motSpeed + 2; // Increase speed by 2 RPM
    if (motSpeed > 15) {
      motSpeed = 15; // Cap at max safe RPM for 28BYJ-48
    }
    delay(50); // Debounce
  }

  // 3. Speed DOWN Button (Pin 4)
  if (downBtnNew == LOW && downBtnOld == HIGH) {
    motSpeed = motSpeed - 2; // Decrease speed by 2 RPM
    if (motSpeed < 0) {
      motSpeed = 0; // Stop motor at 0
    }
    delay(50); // Debounce
  }

  // 4. Direction Toggle Button (Pin 2)
  if (dirBtnNew == LOW && dirBtnOld == HIGH) {
    motorDirection = motorDirection * -1;
    delay(50); // Debounce
  }

  // Save button states for next loop
  dirBtnOld = dirBtnNew;
  upBtnOld = upBtnNew;
  downBtnOld = downBtnNew;

  // 5. Update stepper speed only when it changes
  if (oldMotorSpeed != motSpeed) {
    oldMotorSpeed = motSpeed;
    if (motSpeed > 0) {
      myStepper.setSpeed(motSpeed);
    }
  }

  // 6. Step the motor only if speed > 0 (Prevents blocking at 0 RPM)
  if (motSpeed > 0) {
    myStepper.step(motorDirection * 2);
  }

  // Display status
  Serial.print("Speed (RPM): ");
  Serial.print(motSpeed);
  Serial.print(" | Direction: ");
  Serial.println(motorDirection == 1 ? "CW (1)" : "CCW (-1)");
}