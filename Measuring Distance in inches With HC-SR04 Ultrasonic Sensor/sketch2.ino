#define PIN_TRIG 12
#define PIN_ECHO 11
float pinTravelTime;
float pinTravelDistance;
float distanceToTagert;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
}

void loop() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  pinTravelTime = pulseIn(PIN_ECHO, HIGH);
  delay(25);

  pinTravelDistance = (pinTravelTime*765.*5280.*12)/(3600.*1000000.);

  distanceToTagert=pinTravelDistance/2;

  Serial.print(0);
  Serial.print(" ");
  Serial.print(distanceToTagert);
  Serial.print(" ");
  Serial.println(157.25);
}
