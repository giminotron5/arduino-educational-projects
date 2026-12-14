#include <Arduino.h>
#include <GSM.h>

#define OUTPUT_PIN 13

GSM gsm;

void setup()
{
  Serial.begin(9600);
  //++++++++++++++++++++ Initialize I/O +++++++++++++++++
  pinMode(OUTPUT_PIN, OUTPUT);
  digitalWrite(OUTPUT_PIN, HIGH);
  //++++++++++++++++++++ Initialize SIM800L +++++++++++++++++
  while(!gsm.begin())
  {
    Serial.println(F("[ERROR] -> GSM startup! Please check the GSM module wiring and connections."));
    delay(3000);
  }
  while(!gsm.PrepareForSmsReceive())
  {
    Serial.print(F("[ERROR] -> Prepare for SMS receive."));
    delay(3000);
  }
  while(!gsm.DeleteSMS("ALL"))
  {
    Serial.print(F("[ERROR] -> Delete all SMS."));
    delay(3000);
  }

  Serial.println("Initializing Done.");
}

void loop()
{
  const uint8_t index = gsm.CheckRecieveSMS();
  if(index > 0)
  {
    boolean sendResponseOK = true;
    String  smsNumber      = gsm.ReadSmsNumber(index);
    String  smsText        = gsm.ReadSmsText(index);
    smsNumber.trim();
    smsText.trim();
    smsText.toLowerCase();

    if(smsText == "ON") { digitalWrite(OUTPUT_PIN, LOW); }
    else if(smsText == "OFF") { digitalWrite(OUTPUT_PIN, HIGH); }
    else { sendResponseOK = false; }

    if(sendResponseOK) { gsm.SendSMS(smsNumber, "OK"); }
    else { gsm.SendSMS(smsNumber, "Wrong Command! Send ON or OFF."); }

    delay(1000);
    gsm.DeleteSMS("ALL");
    delay(1000);
  }
}
