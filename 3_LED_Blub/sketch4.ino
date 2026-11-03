int pin3 = 3; // Represents 8
int pin2 = 2; // Represents 4
int pin1 = 1; // Represents 2
int pin0 = 0; // Represents 1 (Least Significant Bit)

int dit = 250;
int dah = 750;
int longW = 2000; // Changed from float to int
String myName = "Haseeb Khan";

void setup() {
  pinMode(pin3, OUTPUT);
  pinMode(pin2, OUTPUT);
  pinMode(pin1, OUTPUT);
  pinMode(pin0, OUTPUT);
}

void loop() {
  delay(longW);
  // 0  (0000)
  digitalWrite(pin0, LOW);
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, LOW);
  digitalWrite(pin3, LOW);
  
  delay(longW);
  // 1  (0001)
  digitalWrite(pin0, HIGH);
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, LOW);
  digitalWrite(pin3, LOW);
  
  delay(longW);
  // 2  (0010)
  digitalWrite(pin0, LOW);
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, LOW);
  digitalWrite(pin3, LOW);
  
  delay(longW);
  // 3  (0011)
  digitalWrite(pin0, HIGH);
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, LOW);
  digitalWrite(pin3, LOW);
  
  delay(longW);
  // 4  (0100)
  digitalWrite(pin0, LOW);
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, HIGH);
  digitalWrite(pin3, LOW);

  delay(longW);
  // 5  (0101)
  digitalWrite(pin0, HIGH);
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, HIGH);
  digitalWrite(pin3, LOW);

  delay(longW);
  // 6  (0110)
  digitalWrite(pin0, LOW);
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, HIGH);
  digitalWrite(pin3, LOW);

  delay(longW);
  // 7  (0111) - FIXED
  digitalWrite(pin0, HIGH);
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, HIGH);
  digitalWrite(pin3, LOW);

  delay(longW);
  // 8  (1000)
  digitalWrite(pin0, LOW);
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, LOW);
  digitalWrite(pin3, HIGH);

  delay(longW);
  // 9  (1001)
  digitalWrite(pin0, HIGH);
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, LOW);
  digitalWrite(pin3, HIGH);

  delay(longW);
  // 10 (1010)
  digitalWrite(pin0, LOW);
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, LOW);
  digitalWrite(pin3, HIGH);

  delay(longW);
  // 11 (1011) - FIXED
  digitalWrite(pin0, HIGH);
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, LOW);
  digitalWrite(pin3, HIGH);

  delay(longW);
  // 12 (1100) - FIXED
  digitalWrite(pin0, LOW);
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, HIGH);
  digitalWrite(pin3, HIGH);

  delay(longW);
  // 13 (1101) - FIXED
  digitalWrite(pin0, HIGH);
  digitalWrite(pin1, LOW);
  digitalWrite(pin2, HIGH);
  digitalWrite(pin3, HIGH);

  delay(longW);
  // 14 (1110)
  digitalWrite(pin0, LOW);
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, HIGH);
  digitalWrite(pin3, HIGH);

  delay(longW);
  // 15 (1111)
  digitalWrite(pin0, HIGH);
  digitalWrite(pin1, HIGH);
  digitalWrite(pin2, HIGH);
  digitalWrite(pin3, HIGH);

  delay(longW);
}