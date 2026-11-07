int LEDpin = 8;
int buttonPin = 9;
int buttonRead;
int LEDState = 0;
int buttonOLD = 1;
int buttonNEW;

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

  buttonNEW = digitalRead(buttonPin);

  Serial.println("Button Read: ");
  Serial.println(buttonNEW);

  if (buttonOLD == 0 && buttonNEW == 1)
  {
      if (LEDState == 0)
      {
        digitalWrite(LEDpin, HIGH);
        LEDState = 1;
      }
      else
      {
        digitalWrite(LEDpin, LOW);
        LEDState = 0;
      }
  }
  buttonOLD = buttonNEW;

  delay(dt);
}
