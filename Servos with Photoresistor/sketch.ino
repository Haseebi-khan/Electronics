#include <Servo.h>

int lightPin = A5;
int lightVal;

int servoPin = 13;
int angle;


Servo myServo; 

int dt = 500;

using namespace std;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(lightPin, INPUT);
  pinMode(servoPin, OUTPUT);

  myServo.attach(servoPin);

}

void loop() {
  // put your main code here, to run repeatedly:
  lightVal = analogRead(lightPin);

  Serial.println(lightVal);
  delay(dt);

  angle = (-18./63.)*lightVal+18.*780./63.;

  myServo.write(angle);
  
  delay(dt);
}
















