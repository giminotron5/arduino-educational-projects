#include "Arduino.h"
#include <SoftwareSerial.h>
#include "GSM.h"

// SoftwareSerial GSM(SIM800L_TX_PIN, SIM800L_RX_PIN); // RX, TX

// #define _DEBUG_    // Uncomment to enable debug

// String _buffer = "";
//++++++++++++++++++++ Functions ++++++++++++++++++++
boolean GSM::begin()
{
  _baud = DEFAULT_BAUD_RATE;			// Default baud rate 9600
  Serial.begin(_baud);

  _buffer.reserve(BUFFER_RESERVE_MEMORY); // Reserve memory to prevent intern fragmention

  Serial.println("AT");
  _buffer = Serial.readString();
  if(!GetResponse())  {return false;}

  Serial.println("AT+CSMP=17,167,0,0");
  _buffer = Serial.readString();
  if(!GetResponse())  {return false;}

  return true;
}
boolean GSM::begin(uint32_t baud)
{
  _baud = baud;
  Serial.begin(_baud);

  _buffer.reserve(BUFFER_RESERVE_MEMORY); // Reserve memory to prevent intern fragmention

  Serial.println("AT");
  _buffer = Serial.readString();
  if(!GetResponse())  {return false;}

  Serial.println("AT+CSMP=17,167,0,0");
  _buffer = Serial.readString();
  if(!GetResponse())  {return false;}

  return true;
}

void GSM::ClearBuffer(void)
{
  _buffer = Serial.readString();
  _buffer = ""; 
}
boolean GSM::GetResponse(void)
{
  if(_buffer.indexOf("OK") != -1)   {return true;}
  return false;
}
boolean GSM::PrepareForSmsReceive(void)
{
  ClearBuffer();

  Serial.println("AT+CMGF=1");
  _buffer = Serial.readString();
  if(!GetResponse()) {return false;}

  ClearBuffer();
  Serial.println("AT+CNMI=2,1,0,0,0");
  _buffer = Serial.readString();
  if(GetResponse()) {return true;}

  return false;
}
const uint8_t GSM::CheckRecieveSMS(void)
{
  boolean flag = false;

  while(Serial.available() > 0)
  {
    flag = true;
    if(Serial.available() > 0)
    {
      _buffer = Serial.readString();
    }
  }
  if(flag)
  {
    if(_buffer.indexOf("CMTI") == -1)  {return 0;}
    return _buffer.substring(_buffer.indexOf(',')+1).toInt();
  }

  return 0;
}
String GSM::ReadSmsNumber(uint8_t index)
{
  ClearBuffer();
  _buffer = "AT+CMGR=";
  _buffer += String(index);

  Serial.println(_buffer);

  _buffer = Serial.readString();
  if(_buffer.indexOf("+CMGR:") != -1)
  {
    // Get SMS Number
    _buffer = _buffer.substring(_buffer.indexOf(",")+2);
    _buffer = _buffer.substring(0, _buffer.indexOf(",")-1);

    return _buffer;
  }

  _buffer = "";
  return _buffer;
}
String GSM::ReadSmsText(uint8_t index)
{
  ClearBuffer();
  _buffer = "AT+CMGR=";
  _buffer += String(index);

  Serial.println(_buffer);
  _buffer = Serial.readString();
  if(_buffer.indexOf("+CMGR:") != -1)
  {
    // Get SMS Text
    _buffer = _buffer.substring(_buffer.indexOf("\"\r\n")+3, _buffer.indexOf("\r\nOK")-2);

    return _buffer;
  }

  _buffer = "";
  return _buffer;
}
void GSM::SmsList(String command = "ALL")
{
  _buffer = "AT+CMGL=\"";
  _buffer += command;
  _buffer += "\"";
  Serial.println(_buffer);

  _buffer = Serial.readString();
  if(_buffer.indexOf("+CMGL:") != -1)
  {
    Serial.println(_buffer);
  }
}
boolean GSM::DeleteSMS(String command = "ALL")
{
  if(!PrepareForSmsReceive())  {return false;}
  
  _buffer = "AT+CMGDA=\"DEL ";
  _buffer += command;
  _buffer += "\"";
  Serial.println(_buffer);

  _buffer = Serial.readString();
  if(GetResponse()) {return true;}

  return false;
}
boolean GSM::SendSMS(String number, char* text)
{
  ClearBuffer();

  // Set SMS to Text Mode
  Serial.println(F("AT+CMGF=1"));
  _buffer = Serial.readString();
  if(!GetResponse()) {return false;}

  // Set Target Number
  _buffer = "AT+CMGS=\"";
  _buffer += number;
  _buffer += "\"";
  Serial.println(_buffer);
  Serial.readString();

  // Write Message
  Serial.print(text);
  _buffer = Serial.readString();

  // Send Message
  Serial.write(0x1A);
  _buffer = Serial.readString();

  if(_buffer.indexOf("ER") != -1)         {return false;}
  else if(_buffer.indexOf("CMGS") != -1)  {return true;}
  else return false;
}

//++++++++++++++++++++ End of Program ! ++++++++++++++++++++