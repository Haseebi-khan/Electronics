#include <Servo.h>

int servoPin = 13;
int servoPos = 0;
Servo myServo; 

using namespace std;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  myServo.attach(servoPin);

}

void loop() {
  // put your main code here, to run repeatedly:
  myServo.write(servoPos);
  if (servoPos == 180)
  {
    servoPos = 0;
  }
  else
  {
    servoPos = 180;
  }

  delay(1000);

}
