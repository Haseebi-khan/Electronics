#include "dht.h"
#include <LiquidCrystal.h>

// RS, E, D4, D5, D6, D7
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const int sensePin = 2;
dht HT;

float H;
float F;
float C;
int setTime = 1000;   

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  delay(1000);
  lcd.clear();
}

void loop() {
  int status = HT.read22(sensePin);

  if (status == DHTLIB_OK) {
    H = HT.humidity;
    C = HT.temperature;
    F = C * 9.0 / 5.0 + 32.0;

    // Line 1: humidity
    lcd.setCursor(0, 0);
    lcd.print("Humidity: ");
    lcd.print(H, 1);          // 1 decimal place
    lcd.print("% ");          // trailing space clears leftover digits

    // Line 2: temperature
    lcd.setCursor(0, 1);
    lcd.print(C, 1);
    lcd.print((char)223);     // degree symbol
    lcd.print("C ");
    lcd.print(F, 1);
    lcd.print((char)223);
    lcd.print("F  ");

    // Serial Monitor
    Serial.print("Humidity: ");
    Serial.print(H);
    Serial.print(" %   Temp: ");
    Serial.print(C);
    Serial.print(" C / ");
    Serial.print(F);
    Serial.println(" F");
  } else {
    lcd.clear();
    lcd.print("Sensor error");
    Serial.print("Read error: ");
    Serial.println(status);
  }

  delay(setTime);
}