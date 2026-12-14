# Simple IR Remote Relay Control with Arduino Uno

An educational Arduino project for switching **nine relay channels with an infrared (IR) remote**. It uses a 7-segment display to show the selected relay or the all-relays state. The code targets an Arduino Uno and uses the IRremote library.

## Features

- Toggle relay channels 1–9 with number buttons on a compatible IR remote.
- Use button `0` to switch all relays on or off together.
- Show the selected channel (or `F` when all relays are switched off) on a 7-segment display.
- Build with PlatformIO or use the Arduino sketch in `product/Arduino/`.

## Hardware

- Arduino Uno
- 9-channel relay board with active-low inputs
- IR receiver module and a compatible IR remote
- One-digit 7-segment display
- Current-limiting resistors for the display segments
- Jumper wires and a suitable power supply

## Wiring

| Component | Arduino Uno pins |
| --- | --- |
| IR receiver signal | D2 |
| Display segments A–G | D3–D9, respectively |
| Relay channels 1–4 | D10–D13 |
| Relay channels 5–9 | A0–A4 |

Connect the receiver and relay-board grounds to Arduino ground. The segment mapping in the sketch assumes a **common-cathode** display; use a resistor for each segment. Check your relay board's input polarity and power requirements before connecting it.

## Build and upload

From this folder, run:

```sh
pio run
pio run --target upload
```

The required IRremote library is declared in `platformio.ini`.

## Remote buttons

The sketch matches the decoded command values below. IR remotes can use different protocols or button codes, so a different remote may require changing the `code[]` values in `src/main.cpp`.

| Button | Command | Action |
| --- | ---: | --- |
| 0 | `0x0D` | Toggle all nine relays |
| 1–9 | `0x0C`, `0x18`, `0x5E`, `0x0B`, `0x1C`, `0x5A`, `0x42`, `0x52`, `0x4A` | Toggle the matching relay |

## Behavior and limitations

Relay outputs are driven **LOW when on** and **HIGH when off**. Relay states are held in RAM and reset when the Arduino restarts. Confirm your receiver's decoded command values before relying on the example mapping.

This is a learning project, not a safety-rated controller. Do not use it as the sole means of controlling hazardous equipment. Mains-voltage wiring should be properly isolated and handled by a qualified person.
