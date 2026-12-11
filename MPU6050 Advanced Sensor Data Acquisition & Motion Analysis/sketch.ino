
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <math.h>

Adafruit_MPU6050 mpu;

// Sensor events
sensors_event_t accel;
sensors_event_t gyro;
sensors_event_t temp;

// Timing
unsigned long previousTime = 0;
const unsigned long interval = 100;

// Constants
const float GRAVITY = 9.80665;
const float MOTION_THRESHOLD = 2.0;
const float FREEFALL_THRESHOLD = 2.0;

void setup() {

  Serial.begin(115200);

  // Initialize MPU6050
  if (!mpu.begin()) {
    Serial.println("MPU6050 not connected!");

    while (1) {
      delay(10);
    }
  }

  // Accelerometer configuration
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);

  // Gyroscope configuration
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);

  // Digital Low Pass Filter
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("==================================");
  Serial.println("       MPU6050 INITIALIZED");
  Serial.println("==================================");

  Serial.print("Accelerometer Range: ");
  Serial.println("+-8 G");

  Serial.print("Gyroscope Range: ");
  Serial.println("+-500 degrees/sec");

  Serial.println("Filter Bandwidth: 21 Hz");
  Serial.println();
}

void loop() {

  unsigned long currentTime = millis();

  if (currentTime - previousTime >= interval) {

    previousTime = currentTime;

    // Read all MPU6050 sensors
    mpu.getEvent(&accel, &gyro, &temp);

    // ==================================
    // 1. ACCELEROMETER
    // ==================================

    float ax = accel.acceleration.x;
    float ay = accel.acceleration.y;
    float az = accel.acceleration.z;

    Serial.println("\n========== ACCELEROMETER ==========");

    Serial.print("X: ");
    Serial.print(ax);
    Serial.println(" m/s^2");

    Serial.print("Y: ");
    Serial.print(ay);
    Serial.println(" m/s^2");

    Serial.print("Z: ");
    Serial.print(az);
    Serial.println(" m/s^2");


    // ==================================
    // 2. GYROSCOPE
    // ==================================

    float gx = gyro.gyro.x;
    float gy = gyro.gyro.y;
    float gz = gyro.gyro.z;

    Serial.println("\n============ GYROSCOPE ============");

    // Library returns radians/second.
    // Convert to degrees/second.

    Serial.print("X: ");
    Serial.print(gx * 180.0 / PI);
    Serial.println(" deg/s");

    Serial.print("Y: ");
    Serial.print(gy * 180.0 / PI);
    Serial.println(" deg/s");

    Serial.print("Z: ");
    Serial.print(gz * 180.0 / PI);
    Serial.println(" deg/s");


    // ==================================
    // 3. TEMPERATURE
    // ==================================

    Serial.println("\n========== TEMPERATURE ============");

    Serial.print("Temperature: ");
    Serial.print(temp.temperature);
    Serial.println(" °C");


    // ==================================
    // 4. ACCELERATION MAGNITUDE
    // ==================================

    float magnitude = sqrt(
      ax * ax +
      ay * ay +
      az * az
    );

    Serial.println("\n======= MOTION MAGNITUDE ==========");

    Serial.print("Total Acceleration: ");
    Serial.print(magnitude);
    Serial.println(" m/s^2");


    // ==================================
    // 5. ROLL AND PITCH
    // ==================================

    float roll = atan2(ay, az) * 180.0 / PI;

    float pitch = atan2(
      -ax,
      sqrt(ay * ay + az * az)
    ) * 180.0 / PI;

    Serial.println("\n========== ORIENTATION ============");

    Serial.print("Roll: ");
    Serial.print(roll);
    Serial.println(" degrees");

    Serial.print("Pitch: ");
    Serial.print(pitch);
    Serial.println(" degrees");


    // ==================================
    // 6. MOTION DETECTION
    // ==================================

    float dynamicAcceleration = fabs(magnitude - GRAVITY);

    Serial.println("\n========== MOTION STATUS ==========");

    if (dynamicAcceleration > MOTION_THRESHOLD) {
      Serial.println("Significant Motion Detected!");
    }
    else {
      Serial.println("No Significant Motion");
    }


    // ==================================
    // 7. FREE FALL DETECTION
    // ==================================

    Serial.println("\n========== FREE FALL ==============");

    if (magnitude < FREEFALL_THRESHOLD) {
      Serial.println("Possible Free Fall Detected!");
    }
    else {
      Serial.println("Normal Acceleration");
    }

    Serial.println("\n==================================");
  }
  delay(500);
}
