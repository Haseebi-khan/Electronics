int yPin = 6;
int rPin = 9;
int yTime = 200;
int rTime = 200;

int delayT = 1000;

void setup() {
  // put your setup code here, to run once:

  pinMode(yPin, OUTPUT);
  pinMode(rPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:

  for (int yBlink = 0; yBlink < 3; yBlink++)
  {
    Serial.println("here 1");
    digitalWrite(yPin, HIGH);
    delay(yTime);
    digitalWrite(yPin, LOW);
    delay(yTime);
  }

  for (int rBlink = 0; rBlink < 5; rBlink++)
  {
    Serial.println("here 2");
    digitalWrite(rPin, HIGH);
    delay(rTime);
    digitalWrite(rPin, LOW);
    delay(rTime);
  }

  delay(delayT);
}
