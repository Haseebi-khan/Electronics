
#include <LiquidCrystal.h>

// LCD connections
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

// Button connections
const int addButton = 2;
const int subButton = 3;
const int mulButton = 4;
const int divButton = 5;

// Numbers for calculation
float num1 = 20;
float num2 = 5;
float result;

void setup() {
  lcd.begin(16, 2);

  pinMode(addButton, INPUT_PULLUP);
  pinMode(subButton, INPUT_PULLUP);
  pinMode(mulButton, INPUT_PULLUP);
  pinMode(divButton, INPUT_PULLUP);

  lcd.setCursor(0, 0);
  lcd.print("Simple Calculator");

  lcd.setCursor(0, 1);
  lcd.print("20 and 5 Ready");

  delay(2000);
  lcd.clear();
}

void loop() {

  if (digitalRead(addButton) == LOW) {
    result = num1 + num2;
    showResult("+");
  }

  if (digitalRead(subButton) == LOW) {
    result = num1 - num2;
    showResult("-");
  }

  if (digitalRead(mulButton) == LOW) {
    result = num1 * num2;
    showResult("*");
  }

  if (digitalRead(divButton) == LOW) {
    if (num2 != 0) {
      result = num1 / num2;
      showResult("/");
    } else {
      lcd.clear();
      lcd.print("Cannot divide");
      lcd.setCursor(0, 1);
      lcd.print("by zero!");
    }
  }
}

void showResult(char operation) {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(num1);
  lcd.print(operation);
  lcd.print(num2);

  lcd.setCursor(0, 1);
  lcd.print("Result: ");
  lcd.print(result);

  delay(300);
  
  // Wait until button is released
  while (
    digitalRead(addButton) == LOW ||
    digitalRead(subButton) == LOW ||
    digitalRead(mulButton) == LOW ||
    digitalRead(divButton) == LOW
  ) {
  }

  delay(200);
}
