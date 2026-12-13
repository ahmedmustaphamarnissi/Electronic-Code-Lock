#include <Arduino.h>
#include <LiquidCrystal.h>
#include <Keypad_I2C.h>
#include <Wire.h>
#include <schSTM32.h>

#define I2CAddress 0x20
#define relay D8

typedef enum { GET_CODE, CHECK_CODE, TRUE_RESULT, FALSE_RESULT } ETAT;
ETAT etat = GET_CODE;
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

const int rs = D2;
const int en = D3;
const int d4 = D4;
const int d5 = D5;
const int d6 = D6;
const int d7 = D7;

LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

int count = 0;
char password [4] = {'1', '2', '5', '7'};
char input [4] ;

unsigned long startTime = 0; 
char key;
bool delayTask = false;
int counter = 0;
void Task_Keypad(void) {
    key = keypad.getKey();
    if (key && count < 4)
  {
    startTime = millis();
    lcd.print('*');
    input[count] = key;
    count++;
  }
}
void Task_FSM(void){
  if(delayTask){
    counter++;
    if(counter > 60){ 
      delayTask = false;
      counter = 0;
     digitalWrite(relay, LOW);
     lcd.clear();

     lcd.setCursor(0, 0);
     lcd.print("Entrer le code :");

     lcd.setCursor(0, 1);
     count = 0;
     return;
    }
  }
    if(millis() - startTime > 7000 && count > 0){
    count = 0;
    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
  }
    if(key == 'C'){
     if (count > 0)
    {
      count--;
      lcd.setCursor(count, 1);
      lcd.print(' ');
      lcd.setCursor(count, 1);
    }

    return;
  }
  if(count ==4){
      if(input[0] == password[0] && input[1] == password[1] && input[2] == password[2] && input[3] == password[3]){
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Code correcte");
        digitalWrite(relay, HIGH);
      }else{
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Code errone");
      }
     delayTask = true;
  }
}



void setup()
{
  pinMode(relay, OUTPUT);
  digitalWrite(relay, LOW);
  Wire.begin();
  keypad.begin();
  lcd.begin(16, 2);

  lcd.setCursor(0, 0);
  lcd.print("Entrer le code :");
  lcd.setCursor(0, 1);

  SCH_Init(100, HERTZ_FORMAT);
  SCH_Add_Task(Task_Keypad, 0, 1);
  SCH_Add_Task(Task_FSM,0, 5);
  SCH_Start();
}

void loop()
{
  SCH_Dispatch_Tasks();
}