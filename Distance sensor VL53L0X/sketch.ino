#include <Wire.h>
#include <VL53L0X.h>

VL53L0X sensor;

const int LED_PIN = 13;                  // Pin connected to the LED
const int THRESHOLD_DISTANCE = 1000;     // Distance in mm to turn ON the LED

void setup() {
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);

  Wire.begin();
  sensor.setTimeout(500);

  if (!sensor.init()) {
    Serial.println("Error: VL53L0X sensor not found! Check the wiring connections.");
    while (1) {}
  }

  sensor.startContinuous();
  Serial.println("VL53L0X sensor successfully initialized!");
}

void loop() {
  int distance = sensor.readRangeContinuousMillimeters();

  if (sensor.timeoutOccurred()) {
    Serial.println("Warning: Sensor TIMEOUT occurred!");
    return;
  }

  Serial.print("Measured Distance: ");
  Serial.print(distance);
  Serial.println(" mm");

  if (distance < THRESHOLD_DISTANCE) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  delay(200);
}
