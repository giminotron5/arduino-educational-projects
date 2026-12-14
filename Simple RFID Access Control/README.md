# Simple Arduino RFID Access Control with MFRC522

This educational Arduino Uno project reads a card or tag with an **MFRC522 RFID reader**, compares its UID with a value in the sketch, and activates a relay output briefly when the UID matches.

## Features

- Read and print presented card UIDs over the serial connection.
- Compare a four-byte UID with the example value in the source.
- Activate the relay output for 1.5 seconds after a match.
- Build with PlatformIO using the MFRC522 library.

## Hardware

- Arduino Uno
- MFRC522 reader module and compatible 13.56 MHz card/tag
- Active-low relay module or a low-voltage indicator on D8
- Jumper wires and an appropriate 3.3 V supply for the reader

## Wiring

The MFRC522 communicates with the Uno over SPI:

| MFRC522 signal | Arduino Uno pin |
| --- | --- |
| SDA / SS | D10 |
| SCK | D13 |
| MOSI | D11 |
| MISO | D12 |
| RST | D9 |
| Relay input | D8 |

Connect reader ground to Arduino ground. MFRC522 boards are **3.3 V devices**; do not connect the reader's VCC pin to 5 V. Check the module's logic-level requirements and use suitable level shifting where needed.

## Build and upload

From this folder, run:

```sh
pio run
pio run --target upload
```

The required MFRC522 library is declared in `platformio.ini`.

## Set your card UID

The example UID is `DE AD BE EF`. Present a card and open the serial monitor at **9600 baud** to read its UID. Update the `card[]` bytes in `src/main.cpp` to match your test card before uploading.

## Security limitations

This project is for learning SPI and RFID basics, not for securing doors or valuables. A UID is not a secret and can often be copied or emulated; this example also has no encryption, tamper detection, or protected credential storage. Never rely on it as production access control.
