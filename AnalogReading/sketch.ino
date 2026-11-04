int redPin=A0;
float V2=0;
int readVal=0;
int delaytime=1000;
void setup()
{
  pinMode(redPin, INPUT);
  Serial.begin(9600);
}


void loop()
{
  readVal=analogRead(redPin);
  V2=(5./1023.)*readVal;
  Serial.println(V2);
  delay(delaytime);
}