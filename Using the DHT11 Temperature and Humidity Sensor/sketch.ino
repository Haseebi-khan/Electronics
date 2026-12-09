#include "dht.h"

const int sensePin = 2;
dht HT;

float H;
float F;
float C;
int setTime = 500;

void setup() {
  Serial.begin(9600);
  delay(1000);
}

void loop() {
  int status = HT.read22(sensePin);

  if (status == DHTLIB_OK) {
    H = HT.humidity;
    C = HT.temperature;
    F = C * 9.0 / 5.0 + 32.0; 

    Serial.print("Humidity: ");
    Serial.print(H);
    Serial.print(" %   Temp: ");
    Serial.print(C);
    Serial.print(" C / ");
    Serial.print(F);
    Serial.println(" F");
  } else {
    Serial.print("Read error: ");
    Serial.println(status);
  }

  delay(setTime);
}