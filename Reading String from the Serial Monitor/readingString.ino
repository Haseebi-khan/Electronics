String myName;
int delayTime=50000;
String msg2 = "Hello Good to see you.";

// three Step =>    Ask, wait, read
String msg = "Whats Your Name: ";

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println(msg);
  while (Serial.available() == 0)
  {
    // its just reading
  }

  myName=Serial.readString();
  Serial.print(myName);
  Serial.println(msg2);

  delay(delayTime);

}

// Whats Your Name: 
// Haseeb
// Hello Haseeb Good to see you.