int lightPin = A2;
int buzzPin=13;
int delayT;
int lightVal; // 750v room light on and 200v off


// m = y2-y1/x2-x1


void setup() {
  Serial.begin(9600);
  pinMode(lightPin, OUTPUT);
  pinMode(buzzPin, OUTPUT);
}

void loop() {
  lightVal = analogRead(lightPin);

  delayT = (9./550.)*lightVal-(9.*200./550.)+1.;

  tone(buzzPin, 262, delayT);
  Serial.println(lightVal);

  delay(delayT);
}