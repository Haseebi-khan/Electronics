#define MQ2pin 8

void setup() {
  Serial.begin(9600);
	delay(200); // allow the MQ2 to warm up
}

int sensorValue; 

void loop() {
  sensorValue = digitalRead(MQ2pin);
  Serial.print("Value: ");
  Serial.println(sensorValue);

  if (sensorValue) {
		Serial.println("  |  Smoke: -");
	} else {
		Serial.println("  |  Smoke: Detected!");
	}

  delay(1500);
}