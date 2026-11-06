int pin8=8;
int num;
int dt=2000;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(pin8, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("Enter the Number: ");

  // pin8, plays 262Hz tone for 0.250 seconds
  // tone(8, 262, 250);

  while (Serial.available() == 0)
  {
    // waiting for reading
  }

  num = Serial.parseInt();
  
  if (num > 10)
  {
    tone(pin8, 262, 225);
    // digitalWrite(pin8, 262);
    delay(dt);
  }


}
