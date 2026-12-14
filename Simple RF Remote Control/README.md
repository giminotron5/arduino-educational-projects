# Simple Arduino RF Remote Control for Four Relays

An educational Arduino Uno project that receives compatible low-cost RF remote codes and toggles **four relay channels**. It uses the RCSwitch library and reports received values and relay states over the serial connection.

## Features

- Receive codes from a compatible 315 MHz or 433 MHz-style OOK remote and receiver pair.
- Toggle four relay outputs independently.
- Print received codes and channel state to the serial monitor at 9600 baud.
- Includes a simple receiver example under `product/Arduino/ReceiveDemo_Simple/`.

## Hardware

- Arduino Uno
- RF receiver module and matching remote (same frequency and supported protocol)
- Four-channel active-low relay board
- Jumper wires and a suitable power supply

## Wiring

| Component | Arduino Uno pin |
| --- | --- |
| RF receiver data output | D2 (external interrupt input) |
| Relay channel 1–4 inputs | D8, D9, D10, D11 |
| Serial monitor | USB connection |

Connect the receiver and relay-board grounds to Arduino ground. Check the RF receiver's voltage requirements and the relay board's input polarity.

## Build and upload

From this folder, run:

```sh
pio run
pio run --target upload
```

The required `rc-switch` library is declared in `platformio.ini`.

## Set up the remote codes

The sketch currently uses example values `123456`, `123457`, `123458`, and `123459` for channels 1–4. These values may not match your remote. Open the serial monitor at **9600 baud**, press each remote button, and update `CODE_CH1` through `CODE_CH4` in `src/main.cpp` with the values you receive. The included `ReceiveDemo_Simple.ino` can also help inspect codes.

## Limitations and safety

The relay states are stored only in RAM and reset when the board restarts. Fixed RF codes are easy to capture and replay, so this is not secure access control. Use a low-voltage test load while learning; relay modules connected to mains voltage require appropriate isolation and qualified handling.
