
int buttonPin1 = 12;
int buttonPin2 = 11;
int LEDPin = 10;
int buzzPin = 2;

int buttonVal1;
int buttonVal2;
int LEDbright=100;

int dt = 100;

void setup() {
  // put your setup code here, to run once:
  pinMode(buttonPin1, INPUT);
  pinMode(buttonPin2, INPUT);
  pinMode(LEDPin, OUTPUT);
  pinMode(buzzPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  
  
  buttonVal1 = digitalRead(buttonPin1);
  buttonVal2 = digitalRead(buttonPin2);

  Serial.print("buttonVal1: ");
  Serial.print(buttonVal1);
  Serial.print(", buttonVal2: ");
  Serial.println(buttonVal2);
  delay(dt);
  Serial.print("LEDbright Value: ");
  Serial.println(LEDbright);

  if (buttonVal1 == 0)
  {
    LEDbright += 5;
  }
  if (buttonVal2 == 0)
  {
    LEDbright -= 5;
  }

  if (LEDbright>255)
  {
    LEDbright = 255;
    tone(buzzPin, 256, 255);
  }
  if (LEDbright<0)
  {
    LEDbright = 0;
    tone(buzzPin, 256, 255);
  }

  analogWrite(LEDPin,LEDbright);

}






// checking buttons

// buttonVal1: 1, buttonVal2: 1
// buttonVal1: 1, buttonVal2: 1
// buttonVal1: 1, buttonVal2: 1
// buttonVal1: 0, buttonVal2: 1
// buttonVal1: 0, buttonVal2: 1
// buttonVal1: 0, buttonVal2: 1
// buttonVal1: 1, buttonVal2: 1
// buttonVal1: 1, buttonVal2: 0