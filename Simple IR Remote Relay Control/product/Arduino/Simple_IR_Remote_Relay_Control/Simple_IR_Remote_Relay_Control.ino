#include <Arduino.h>
#include <IRremote.hpp>

#define IR_PIN 2

byte seg[]   = {3, 4, 5, 6, 7, 8, 9};
byte relay[] = {10, 11, 12, 13, A0, A1, A2, A3, A4};

// IR remote key's (0 ~ 9) code
byte code[] = {
  0x0D, // 0
  0x0C, // 1
  0x18, // 2
  0x5E, // 3
  0x0B, // 4
  0x1C, // 5
  0x5A, // 6
  0x42, // 7
  0x52, // 8
  0x4A  // 9
};

// 7-Segment display mapping:
//
// bit 0 = A
// bit 1 = B
// bit 2 = C
// bit 3 = D
// bit 4 = E
// bit 5 = F
// bit 6 = G
//
byte digit[] = {
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111  // 9
};

byte F = 0b01110001;

// Store relays state (ON/OFF)
bool state[9];

void show(byte n)
{
  for(byte i = 0; i < 7; i++) digitalWrite(seg[i], bitRead(digit[n], i));
}

void showF()
{
  for(byte i = 0; i < 7; i++) digitalWrite(seg[i], bitRead(F, i));
}

void setup()
{

  for(byte i = 0; i < 7; i++) pinMode(seg[i], OUTPUT);

  for(byte i = 0; i < 9; i++)
  {
    pinMode(relay[i], OUTPUT);
    digitalWrite(relay[i], HIGH);
  }

  IrReceiver.begin(IR_PIN);

  show(0);
}

void loop()
{
  if(!IrReceiver.decode()) return;

  byte c = IrReceiver.decodedIRData.command;

  // Control all relays with key 0
  if(c == code[0])
  {
    bool allOff = true;

    for(byte i = 0; i < 9; i++)
    {
      if(state[i]) allOff = false;
    }

    for(byte i = 0; i < 9; i++)
    {
      state[i] = allOff;
      digitalWrite(relay[i], allOff ? LOW : HIGH);
    }

    if(allOff) show(0);
    else showF();
  }

  // Control relays with keys 1~9
  for(byte i = 1; i < 10; i++)
  {
    if(c == code[i])
    {
      state[i - 1] = !state[i - 1];

      digitalWrite(relay[i - 1], state[i - 1] ? LOW : HIGH);

      show(i);
    }
  }

  IrReceiver.resume();
}
