#include <Arduino.h>
#include <Keypad.h>
#include <LiquidCrystal.h>

const int     rs = A0, en = A1, d4 = A2, d5 = A3, d6 = A4, d7 = A5;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

char keys[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rows[4] = {5, 4, 3, 2};
byte cols[4] = {9, 8, 7, 6};

Keypad keypad = Keypad(makeKeymap(keys), rows, cols, 4, 4);

char password[] = "1234";
char input[5];
byte count = 0;

void setup()
{
  pinMode(13, OUTPUT);
  pinMode(13, HIGH);

  lcd.begin(16, 2);
  lcd.print("Enter Password:");
}

void loop()
{
  char key = keypad.getKey();

  if(key >= '0' && key <= '9')
  {
    input[count++] = key;
    lcd.setCursor(count - 1, 1);
    lcd.print('*');

    if(count == 4)
    {
      input[4] = '\0';

      lcd.clear();

      if(strcmp(input, password) == 0)
      {
        lcd.print("Access Granted");
        digitalWrite(13, LOW);
        delay(1000);
        digitalWrite(13, HIGH);
      }
      else
      {
        lcd.print("Wrong Password");
        digitalWrite(13, HIGH);
        delay(2000);
      }

      lcd.clear();
      lcd.print("Enter Password:");
      count = 0;
    }
  }
}
