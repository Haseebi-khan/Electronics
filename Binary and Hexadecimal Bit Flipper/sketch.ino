int latchPin = 11;
int clockPin = 9;
int dataPin = 12;

byte myByte = 0x0F;
byte myByteFlipped;

int dt = 1000;

void setup() {
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {

  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, LSBFIRST, myByte);
  digitalWrite(latchPin, HIGH);

  delay(dt);

  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, LSBFIRST, ~myByte);
  digitalWrite(latchPin, HIGH);

  delay(dt);
}