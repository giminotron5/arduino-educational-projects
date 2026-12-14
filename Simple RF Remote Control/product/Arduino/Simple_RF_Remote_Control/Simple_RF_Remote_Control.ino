#include <Arduino.h>
#include <RCSwitch.h>

#define RF_RECEIVER_PIN 2
#define RELAY1_PIN      8
#define RELAY2_PIN      9
#define RELAY3_PIN      10
#define RELAY4_PIN      11

RCSwitch mySwitch = RCSwitch();

unsigned long CODE_CH1 = 123456;
unsigned long CODE_CH2 = 123457;
unsigned long CODE_CH3 = 123458;
unsigned long CODE_CH4 = 123459;

bool relay1State = false;
bool relay2State = false;
bool relay3State = false;
bool relay4State = false;

void setup()
{
  Serial.begin(9600);

  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);
  pinMode(RELAY3_PIN, OUTPUT);
  pinMode(RELAY4_PIN, OUTPUT);
  digitalWrite(RELAY1_PIN, HIGH);
  digitalWrite(RELAY2_PIN, HIGH);
  digitalWrite(RELAY3_PIN, HIGH);
  digitalWrite(RELAY4_PIN, HIGH);

  mySwitch.enableReceive(digitalPinToInterrupt(RF_RECEIVER_PIN));

  Serial.println("RF Relay Controller");
  Serial.println("-------------------");
  Serial.println("Waiting for remote...");
}

void loop()
{
  if(mySwitch.available())
  {
    unsigned long receivedCode = mySwitch.getReceivedValue();
    Serial.print("Received Code: ");
    Serial.println(receivedCode);
    Serial.println("-------------------");

    if(receivedCode == CODE_CH1)
    {
      relay1State = !relay1State;
      digitalWrite(RELAY1_PIN, relay1State ? LOW : HIGH);

      Serial.print("Relay 1: ");
      Serial.println(relay1State ? "ON" : "OFF");
    }
    else if(receivedCode == CODE_CH2)
    {
      relay2State = !relay2State;
      digitalWrite(RELAY2_PIN, relay2State ? LOW : HIGH);

      Serial.print("Relay 2: ");
      Serial.println(relay2State ? "ON" : "OFF");
    }
    else if(receivedCode == CODE_CH3)
    {
      relay3State = !relay3State;
      digitalWrite(RELAY3_PIN, relay3State ? LOW : HIGH);

      Serial.print("Relay 3: ");
      Serial.println(relay3State ? "ON" : "OFF");
    }
    else if(receivedCode == CODE_CH4)
    {
      relay4State = !relay4State;
      digitalWrite(RELAY4_PIN, relay4State ? LOW : HIGH);

      Serial.print("Relay 4: ");
      Serial.println(relay4State ? "ON" : "OFF");
    }

    mySwitch.resetAvailable();
  }
}
