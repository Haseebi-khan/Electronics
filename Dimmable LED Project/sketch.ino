int potPin = A1;
int gPin = 10;
int potVal;
float LEDVal;

int delayT = 100;

void setup()
{
  pinMode(potPin, INPUT);
  pinMode(gPin, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  potVal = analogRead(potPin);
  LEDVal = (255.0 / 1023.0) * potVal;
  analogWrite(gPin, LEDVal);
  
  Serial.print(potVal);
  Serial.print(" - ");
  Serial.println(LEDVal);

  delay(delayT);
}