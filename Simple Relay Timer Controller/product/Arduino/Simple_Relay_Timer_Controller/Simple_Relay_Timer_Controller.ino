#include <Arduino.h>
#include <LiquidCrystal.h>

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

#define SET   8
#define UP    9
#define DOWN  10
#define RELAY 13

// Clock variable
int           h = 12;
int           m = 0;
unsigned long t = 0;

// Relay ON time variables
int onH = 8;
int onM = 0;

// Relay OFF time variables
int offH = 18;
int offM = 0;

int mode = 0;

void setup()
{
  pinMode(SET, INPUT_PULLUP);
  pinMode(UP, INPUT_PULLUP);
  pinMode(DOWN, INPUT_PULLUP);

  pinMode(RELAY, OUTPUT);
  digitalWrite(RELAY, HIGH);

  lcd.begin(16, 2);
}

void loop()
{
  /*----------------------------------------------*/
  // Change mode
  if(!digitalRead(SET))
  {
    mode++;

    if(mode > 6) mode = 0;

    delay(300);
  }

  // Set clock hour
  if(mode == 1 && !digitalRead(UP))
  {
    h++;
    if(h == 24) h = 0;
    delay(200);
  }
  if(mode == 1 && !digitalRead(DOWN))
  {
    h--;
    if(h < 0) h = 23;
    delay(200);
  }

  // Set clock minute
  if(mode == 2 && !digitalRead(UP))
  {
    m++;
    if(m == 60) m = 0;
    delay(200);
  }
  if(mode == 2 && !digitalRead(DOWN))
  {
    m--;
    if(m < 0) m = 59;
    delay(200);
  }

  // Set relay ON hour
  if(mode == 3 && !digitalRead(UP))
  {
    onH++;
    if(onH == 24) onH = 0;
    delay(200);
  }
  if(mode == 3 && !digitalRead(DOWN))
  {
    onH--;
    if(onH < 0) onH = 23;
    delay(200);
  }

  // Set relay ON minute
  if(mode == 4 && !digitalRead(UP))
  {
    onM++;
    if(onM == 60) onM = 0;
    delay(200);
  }
  if(mode == 4 && !digitalRead(DOWN))
  {
    onM--;
    if(onM < 0) onM = 59;
    delay(200);
  }

  // Set relay OFF hour
  if(mode == 5 && !digitalRead(UP))
  {
    offH++;
    if(offH == 24) offH = 0;
    delay(200);
  }
  if(mode == 5 && !digitalRead(DOWN))
  {
    offH--;
    if(offH < 0) offH = 23;
    delay(200);
  }

  // Set relay OFF minute
  if(mode == 6 && !digitalRead(UP))
  {
    offM++;
    if(offM == 60) offM = 0;
    delay(200);
  }
  if(mode == 6 && !digitalRead(DOWN))
  {
    offM--;
    if(offM < 0) offM = 59;
    delay(200);
  }

  /*----------------------------------------------*/
  // Clock Timer
  if(millis() - t >= 60000)
  {
    t = millis();

    m++;

    if(m == 60)
    {
      m = 0;
      h++;
    }

    if(h == 24) h = 0;
  }

  // Convert time to minute
  int now     = h * 60 + m;
  int onTime  = onH * 60 + onM;
  int offTime = offH * 60 + offM;

  /*----------------------------------------------*/
  // Relay control
  if(now >= onTime && now < offTime) digitalWrite(RELAY, LOW); // Turn ON
  else digitalWrite(RELAY, HIGH);                              // Turn OFF

  /*----------------------------------------------*/
  // Display
  lcd.clear();

  // Normal mode
  if(mode == 0)
  {
    /*----------------------------------------------*/
    // example: TIME 12:00 [OFF]
    lcd.setCursor(0, 0);
    lcd.print("TIME ");

    if(h < 10) lcd.print("0");
    lcd.print(h);
    lcd.print(":");

    if(m < 10) lcd.print("0");
    lcd.print(m);

    lcd.print(" ");

    if(digitalRead(RELAY) == LOW) lcd.print("[ON]");
    else lcd.print("[OFF]");

    /*----------------------------------------------*/
    // example: N 08:00 F 18:00
    lcd.setCursor(0, 1);
    lcd.print("N ");

    if(onH < 10) lcd.print("0");
    lcd.print(onH);
    lcd.print(":");

    if(onM < 10) lcd.print("0");
    lcd.print(onM);

    lcd.print(" F ");

    if(offH < 10) lcd.print("0");
    lcd.print(offH);
    lcd.print(":");

    if(offM < 10) lcd.print("0");
    lcd.print(offM);
  }

  // Display set clock
  if(mode == 1 || mode == 2)
  {
    lcd.setCursor(0, 0);
    lcd.print("SET TIME ");
    if(mode == 1) lcd.print("HOUR");
    else lcd.print("MINUTE");

    lcd.setCursor(0, 1);
    lcd.print("CLOCK ");

    if(h < 10) lcd.print("0");
    lcd.print(h);
    lcd.print(":");

    if(m < 10) lcd.print("0");
    lcd.print(m);
  }

  // Display set relay ON time
  if(mode == 3 || mode == 4)
  {
    lcd.setCursor(0, 0);
    lcd.print("SET ON TIME");

    lcd.setCursor(0, 1);
    if(mode == 3) lcd.print("HOUR ");
    else lcd.print("MINUTE ");

    if(onH < 10) lcd.print("0");
    lcd.print(onH);
    lcd.print(":");

    if(onM < 10) lcd.print("0");
    lcd.print(onM);
  }

  // Display set relay OFF time
  if(mode == 5 || mode == 6)
  {
    lcd.setCursor(0, 0);
    lcd.print("SET OFF TIME");

    lcd.setCursor(0, 1);
    if(mode == 5) lcd.print("HOUR ");
    else lcd.print("MINUTE ");

    if(offH < 10) lcd.print("0");
    lcd.print(offH);
    lcd.print(":");

    if(offM < 10) lcd.print("0");
    lcd.print(offM);
  }

  delay(100);
}

