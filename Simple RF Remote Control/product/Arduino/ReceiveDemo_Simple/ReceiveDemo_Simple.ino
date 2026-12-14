#include <RCSwitch.h>

#define RF_RECEIVER_PIN 2

RCSwitch mySwitch = RCSwitch();

void setup()
{
  Serial.begin(9600);

  mySwitch.enableReceive(digitalPinToInterrupt(RF_RECEIVER_PIN));
}

void loop()
{
  if(mySwitch.available())
  {
    Serial.print("Code: ");
    Serial.print(mySwitch.getReceivedValue());

    Serial.print("   Bits: ");
    Serial.print(mySwitch.getReceivedBitlength());

    Serial.print("   Protocol: ");
    Serial.println(mySwitch.getReceivedProtocol());

    mySwitch.resetAvailable();
  }
}
