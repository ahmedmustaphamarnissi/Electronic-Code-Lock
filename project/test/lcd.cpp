#include <Arduino.h>
#include <LiquidCrystal.h>

const int rs = D2, en = D3, d4 = D4, d5 = D5, d6 = D6, d7 = D7;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

void setup() {
  
  lcd.begin(16, 2);
  lcd.setCursor(0, 1);
  lcd.print("Entrer le code :");
}

void loop() {}