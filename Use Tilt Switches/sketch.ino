int tiltPin = 2;
int RedPin = 11;
int GreenPin = 12;

void setup() {
  // put your setup code here, to run once:
  pinMode(tiltPin, INPUT);
  pinMode(RedPin, OUTPUT);
  pinMode(GreenPin, OUTPUT);
  digitalWrite(tiltPin, HIGH);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  int tiltVal = digitalRead(tiltPin);
  Serial.println(tiltVal);

  if (tiltVal == 0)
  {
    digitalWrite(GreenPin , HIGH);
    digitalWrite(RedPin, LOW);
  }
  else if(tiltVal == 1)
  {
    digitalWrite(RedPin, HIGH);
    digitalWrite(GreenPin, LOW);
  }
}
