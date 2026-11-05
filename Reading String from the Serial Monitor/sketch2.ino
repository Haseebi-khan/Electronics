int delayTime=50000;

int redPin = 12;
int greenPin = 11;
int bluePin = 10;

String msg = "What color LED do you want: ";
String myColor;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

int delayc = 200;


void loop() {
  // put your main code here, to run repeatedly:
  Serial.print(msg);
  while (Serial.available() == 0)
  {
    // its just reading
  }
  myColor = Serial.readString();
  myColor.trim(); // Add this line!
  if (myColor == "red")
  {
    digitalWrite(redPin, HIGH);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, LOW);
  }
  if (myColor == "green")
  {
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, HIGH);
    digitalWrite(bluePin, LOW);

  }
  if (myColor == "blue")
  {
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, HIGH);

  }
  Serial.println();
}
