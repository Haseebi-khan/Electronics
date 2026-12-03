int latchPin = 11;
int clockPin = 9;
int dataPin = 12;

byte bytes = 0b11111111;
int dt=500;

void setup() {
  // put your setup code here, to run once:
  pinMode(latchPin, OUTPUT);
  pinMode(clockPin, OUTPUT);
  pinMode(dataPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:

  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, LSBFIRST, bytes);
  digitalWrite(latchPin, HIGH);

  Serial.println(bytes, BIN);

  bytes = bytes * 2;

  delay(dt);
}







// Logical Shift Left: 
//   bytes = bytes / 2;

// 1010101
// 101010
// 10101
// 1010
// 101
// 10
// 1
// 0


// Logical Shift Right:
  // bytes = bytes * 2;
  
// 11111111
// 11111110
// 11111100
// 11111000
// 11110000
// 11100000
// 11000000
// 10000000
// 0