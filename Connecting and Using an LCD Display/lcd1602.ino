// LCD1602 to Arduino Uno connection example
#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);


void setup() {
  lcd.begin(16, 2);
}

void loop() 
{
  lcd.setCursor(0,0);
  lcd.print("I m Done with it");
  lcd.setCursor(0,1);
  lcd.print("Hy Look Here!");
  delay(500);
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Haseeb Khan");
  lcd.setCursor(0,1);
  lcd.print("Hy Look Here!");
  delay(500);

}