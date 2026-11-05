int delayTime=50000;

int redPin = 13;
int greenPin = 12;
int bluePin = 11;
String myColor;

String msg = "What Color Do You Want?";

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

  Serial.println(msg);
  while (Serial.available() == 0){
    // waiting for reading.
  }

  myColor=Serial.readString();
  myColor.trim(); // ADD THIS LINE to remove hidden newline characters
  if (myColor == "red" || myColor == "RED")
  {
    digitalWrite(redPin, HIGH);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, LOW);
  }
  if (myColor == "blue" || myColor == "BLUE")
  {
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, LOW);
    digitalWrite(bluePin, HIGH);
  }
  if (myColor == "green" || myColor == "Green")
  {
    digitalWrite(redPin, LOW);
    digitalWrite(greenPin, HIGH);
    digitalWrite(bluePin, LOW);
  }

}
