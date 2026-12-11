#include <IRremote.hpp>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

// MPU6050
Adafruit_MPU6050 mpu;
sensors_event_t event;

// Timing
unsigned long previousTime = 0;
const unsigned long interval = 500;

void setup() {
  Serial.begin(115200);

  // Initialize MPU6050
  if (!mpu.begin()) {
    Serial.println("MPU6050 not connected!");
    while (1) {
      delay(10);
    }
  }

  Serial.println("MPU6050 Ready!");
}

void loop() {
  // ---------------- MPU6050 ----------------

  unsigned long currentTime = millis();

  if (currentTime - previousTime >= interval) {

    previousTime = currentTime;

    mpu.getAccelerometerSensor()->getEvent(&event);

    Serial.print("[");
    Serial.print(millis());

    Serial.print("] X: ");
    Serial.print(event.acceleration.x);

    Serial.print(", Y: ");
    Serial.print(event.acceleration.y);

    Serial.print(", Z: ");
    Serial.print(event.acceleration.z);

    Serial.println(" m/s^2");
  }
}
