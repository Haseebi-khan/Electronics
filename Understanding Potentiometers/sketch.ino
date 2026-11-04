int Pin =A0;
int readVal;
float v2;

void setup()
{
  Serial.begin(9600);
  pinMode(A0, INPUT);

}


void loop()
{
  int readVal = analogRead(Pin);
  v2 = (5./1023.)*readVal;
  Serial.println(v2);
  delay(100);

}