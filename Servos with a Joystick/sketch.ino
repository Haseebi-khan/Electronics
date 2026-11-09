#include <Servo.h>
// joystick
int xpin = A2;
int ypin = A3;
int spin = 10;

// servo
int xservoPin = 12;
int yservoPin = 11;
int BuzzPin = 7;

// angles
int WVx; 
int WVy; 

// joystick value
int xval; 
int yval; 
int sval; 
int dt = 200; 

Servo myServo1; 
Servo myServo2; 

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(xpin, INPUT);
  pinMode(ypin, INPUT);
  pinMode(spin, INPUT);
  pinMode(xservoPin, OUTPUT);
  pinMode(yservoPin, OUTPUT);
  pinMode(BuzzPin, OUTPUT);
  
  myServo1.attach(xservoPin);
  myServo2.attach(yservoPin);

  digitalWrite(spin, HIGH);
}

void loop() {
  // put your main code here, to run repeatedly:
  
  xval = analogRead(xpin);
  WVx = (180./1023.)*xval;

  yval = analogRead(ypin);
  WVy = (180./1023.)*yval;

  sval = digitalRead(spin);

  myServo1.write(WVx);
  myServo2.write(WVy);

  if (sval == 0)
  {
    tone(BuzzPin, 256, 200);
  }


  Serial.print("X value: ");
  Serial.print(xval);
  Serial.print(", Y value: ");
  Serial.print(yval);
  Serial.print(", Switch State: ");
  Serial.println(sval);

  delay(dt);
}
