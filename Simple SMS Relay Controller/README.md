# Simple SMS Relay Controller with Arduino and SIM800L

An educational GSM project that monitors incoming text messages and is intended to switch an Arduino output in response to `ON` and `OFF` commands. It uses a SIM800L-compatible modem and includes a small GSM helper library in `lib/GSM/`.

> **Known issue:** The current sketch converts each received message to lowercase and then compares it with uppercase strings (`"ON"` and `"OFF"`). As written, these comparisons do not match, so the relay commands will not work until the comparisons are corrected.

## Hardware

- Arduino Uno
- SIM800L GSM/GPRS module and an active SIM card with SMS service
- Relay module or a low-voltage test load on D13
- Separate, stable supply suitable for the SIM800L's voltage and burst-current requirements
- Jumper wires and a shared ground

## Wiring and serial-port note

The included `GSM.cpp` implementation uses Arduino's **hardware `Serial` port**. Its comments and `DEFAULT_RX_PIN` / `DEFAULT_TX_PIN` definitions mention D10 and D11, but those pins are not used by the implementation.

| Connection | Arduino Uno |
| --- | --- |
| SIM800L TX | D0 / RX |
| SIM800L RX | D1 / TX (use suitable logic-level conversion if required) |
| SIM800L GND | GND |
| Relay input | D13 |

Power the modem from a supply appropriate for your specific SIM800L board; do not assume the Arduino 5 V pin can provide the required current. The modem and Arduino need a common ground. Because the modem uses D0/D1, disconnect or isolate it as needed when uploading sketches or using the USB serial monitor.

## Intended behavior

After startup, the sketch prepares the modem to receive SMS messages. The intended commands are:

| SMS text | Intended output |
| --- | --- |
| `ON` | Drive D13 LOW |
| `OFF` | Drive D13 HIGH |

The output is active-low in this example. The sender number is read from the received message and used for the reply; the example does not authenticate or restrict senders.

## Build and upload

From this folder, run:

```sh
pio run
pio run --target upload
```

The GSM helper is included locally in `lib/GSM/`, so no extra library download is required.

## Security and reliability limitations

Correct the lowercase/uppercase comparison issue before testing commands. The example has no sender allowlist, command authentication, rate limiting, or robust error recovery. Do not use it to control safety-critical equipment. GSM service availability, SIM configuration, antenna, network support, and power stability all affect operation.
