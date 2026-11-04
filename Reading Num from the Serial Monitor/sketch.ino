int myNumber;
int redPin = 9;
int delayTime=50000;
String msg2 = "Your Num is: ";
int numBlicks;
int blickT = 500;


// three Step =>    Ask, wait, read
String msg = "How many blicks do you want: ";

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(redPin, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println(msg);
  while (Serial.available() == 0)
  {
    // its just reading
  }

  numBlicks=Serial.parseInt();

  for (int i = 0; i < numBlicks; i++)
  {
    digitalWrite(redPin, HIGH);
    delay(blickT);
    digitalWrite(redPin, LOW);
    delay(blickT);
    Serial.println(i+1);
  }



  delay(delayTime);

}

// Please Enter your Num: 55
// Your Num is: 55