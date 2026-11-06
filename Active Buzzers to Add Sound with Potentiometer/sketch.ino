int pin8=8;
int num;
int dt=2000;
int pinae =A3;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(pin8, OUTPUT);
  pinMode(pinae, INPUT);
}

float potvalue;

void loop() {
  // put your main code here, to run repeatedly:
  potvalue = analogRead(pinae);

  if (potvalue > 1000)
  {
    // pin8, plays 262Hz tone for 0.250 seconds
    tone(pin8, 262, 225);
    // digitalWrite(pin8, 262);
  }


}
