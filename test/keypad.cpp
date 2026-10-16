#include <Arduino.h>
#include <Keypad_I2C.h>
#include <Wire.h>

#define I2CAddress 0x20

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'F'},
  {'4', '5', '6', 'E'},
  {'7', '8', '9', 'D'},
  {'A', '0', 'B', 'C'}
};

byte rowPins[ROWS] = {3, 2, 1, 0};
byte colPins[COLS] = {7, 6, 5, 4};

Keypad_I2C keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS,
  I2CAddress,
  PCF8574
);

void setup()
{
  Serial.begin(115200);

  Wire.begin();

  keypad.begin();

  Serial.println("Keypad ready!");
}

void loop()
{
  char key = keypad.getKey();

  if (key)
  {
    Serial.print("Key Pressed: ");
    Serial.println(key);
  }
}