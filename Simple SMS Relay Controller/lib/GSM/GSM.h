/*
 *   DEFAULT PINOUT:
 *        _____________________________
 *       |  ARDUINO UNO >>>   Sim800L  |
 *        -----------------------------
 *            GND      >>>   GND
 *        RX  10       >>>   TX
 *        TX  11       >>>   RX
 *
 *   POWER SOURCE 4.2V >>> VCC
*/

#ifndef GSM_h
#define GSM_h
#include <Arduino.h>

// #define _DEBUG_    // Uncomment to enable debug

#define DEFAULT_RX_PIN 		10
#define DEFAULT_TX_PIN 		11

#define BUFFER_RESERVE_MEMORY	255
#define DEFAULT_BAUD_RATE		9600

class GSM
{
private:
  uint32_t _baud;
  String _buffer;

  void ClearBuffer(void);
  boolean GetResponse(void);

public:

  uint8_t	RX_PIN;
  uint8_t TX_PIN;

  boolean begin();					//Default baud 9600
  boolean begin(uint32_t baud);

  const uint8_t CheckRecieveSMS();
  bool PrepareForSmsReceive();
  bool SendSMS(String number, char* text);
  String ReadSmsText(uint8_t index);
  String ReadSmsNumber(uint8_t index);
  void SmsList(String command = "ALL");
  bool DeleteSMS(String command = "ALL");
};

#endif
