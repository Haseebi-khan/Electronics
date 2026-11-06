int redPin = 9;
int greenPin = 8;
int lightPin = A0;
int lightVal;
int delayValue = 250;

void setup() {
  Serial.begin(9600);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(lightPin, INPUT); 
}

void loop() {
  lightVal = analogRead(lightPin);
  Serial.println(lightVal);

  if (lightVal < 500) {
    digitalWrite(greenPin, HIGH);
    digitalWrite(redPin, LOW);
  }
  
  if (lightVal >= 500) {
    digitalWrite(greenPin, LOW);
    digitalWrite(redPin, HIGH);
  }

  delay(delayValue);
}