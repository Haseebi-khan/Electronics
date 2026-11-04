int myPin =A2;
int readVal;
float v2;
int delayT=400;
int redPin=9;
void setup()
{
  Serial.begin(9600);
  pinMode(myPin, INPUT);
  pinMode(redPin, OUTPUT);

}


void loop()
{
  int readVal = analogRead(myPin);
  v2 = (5./1023.)*readVal;
  Serial.print("Potentiometer Voltage is: ");
  Serial.println(v2);
  if (v2>4.2)
  {
    digitalWrite(redPin, HIGH);
  }
  else if (v2 < 4.0)
  {
    digitalWrite(redPin, LOW);
  }


  delay(delayT);
}