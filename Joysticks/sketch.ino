int Xpin = A1;
int Ypin = A2;
int Spin = 11;

int Xval;
int Yval;
int Sval;

int dt = 150;


void setup() {
  // put your setup code here, to run once:
  pinMode(Xpin, INPUT);
  pinMode(Ypin, INPUT);
  pinMode(Spin, INPUT);
  Serial.begin(9600);
  digitalWrite(Spin, HIGH);
}

void loop() {
  // put your main code here, to run repeatedly:
  Xval = analogRead(Xpin);
  Yval = analogRead(Ypin);
  Sval = digitalRead(Spin);
  delay(dt);

  Serial.print("X value: ");
  Serial.print(Xval);
  Serial.print(", Y value: ");
  Serial.print(Yval);
  Serial.print(", Switch State: ");
  Serial.println(Sval);

}
