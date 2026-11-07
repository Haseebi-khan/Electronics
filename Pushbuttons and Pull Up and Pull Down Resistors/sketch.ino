int LEDpin = 8;
int buttonPin = 9;
int buttonRead;

int LEDgreenpin = 6;
int buttonSmallPin = 7;
int buttonSmallRead;

int dt = 500;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(LEDpin, OUTPUT);
  pinMode(buttonPin, INPUT);

  // Small button
  pinMode(LEDgreenpin, OUTPUT);
  pinMode(buttonSmallPin, INPUT);

}

void loop() {
  // put your main code here, to run repeatedly:

  buttonRead = digitalRead(buttonPin);

  Serial.println("Button Read: ");
  Serial.println(buttonRead);

  if (buttonRead == LOW) {
    digitalWrite(LEDpin, HIGH); 
  } else {
    digitalWrite(LEDpin, LOW);
  }


  //Small Buttom 
  buttonSmallRead = digitalRead(buttonSmallPin);

  Serial.println("Small Button Read: ");
  Serial.println(buttonSmallRead);

  if (buttonSmallRead == LOW) {
    digitalWrite(LEDgreenpin, HIGH); 
  } else {
    digitalWrite(LEDgreenpin, LOW);
  }


  delay(dt);
}
