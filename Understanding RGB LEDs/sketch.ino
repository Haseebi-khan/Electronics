int redPin = 13;
int greenPin = 12;
int bluePin = 11;
String myColor;

String msg = "What Color Do You Want?";

void setup() {
  Serial.begin(9600);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void loop() {
  Serial.println(msg);
  while (Serial.available() == 0){
    // waiting for reading.
  }

  myColor = Serial.readString();
  myColor.trim(); 

  if (myColor == "red" || myColor == "RED")
  {
    digitalWrite(redPin, HIGH);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, LOW);
  }
  else if (myColor == "blue" || myColor == "BLUE")
  {
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, HIGH);
  }
  else if (myColor == "green" || myColor == "Green")
  {
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, HIGH);
    digitalWrite(bluePin, LOW);
  }
}