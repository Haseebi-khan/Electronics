// Monitors the MB102 power supply rails and the 9V battery voltage.
const int RAIL_A_PIN = 2;      // PSU RAIL_A
const int RAIL_B_PIN = 3;      // PSU RAIL_B
const int VMON_PIN   = A0;     // PSU VMON = VIN / 3 (voltage divider)
const float DIVIDER  = 3.0;

void setup() {
  Serial.begin(9600);
  pinMode(RAIL_A_PIN, INPUT);
  pinMode(RAIL_B_PIN, INPUT);
  Serial.println("Battery + MB102 power supply monitor");
}

void loop() {
  float vbat = analogRead(VMON_PIN) * 5.0 / 1023.0 * DIVIDER;

  Serial.print("Battery: ");
  Serial.print(vbat, 1);
  Serial.print(" V");
  if (vbat < 6.5) Serial.print(" (LOW!)");

  Serial.print(" | Rail A: ");
  Serial.print(digitalRead(RAIL_A_PIN) ? "ON" : "OFF");
  Serial.print(" | Rail B: ");
  Serial.println(digitalRead(RAIL_B_PIN) ? "ON" : "OFF");

  delay(1000);
}
