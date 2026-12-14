#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

#define RELAY_PIN     8
#define RC522_SS_PIN  10
#define RC522_RST_PIN 9

MFRC522 rfid(RC522_SS_PIN, RC522_RST_PIN);

// Valid card UID
byte card[] = {0xDE, 0xAD, 0xBE, 0xEF};

void setup()
{
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);

  Serial.begin(9600);

  SPI.begin();
  rfid.PCD_Init();
}

void loop()
{
  if(!rfid.PICC_IsNewCardPresent()) return;
  if(!rfid.PICC_ReadCardSerial()) return;

  Serial.print("UID: ");

  bool ok = true;

  for(byte i = 0; i < rfid.uid.size; i++)
  {
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");

    if(i < 4 && rfid.uid.uidByte[i] != card[i]) ok = false;
  }

  Serial.println();

  if(ok && rfid.uid.size == 4)
  {
    Serial.println("Access Granted");

    digitalWrite(RELAY_PIN, LOW);
    delay(1500);
    digitalWrite(RELAY_PIN, HIGH);
  }
  else { Serial.println("Access Denied"); }

  rfid.PICC_HaltA();
}
