# Simple Arduino Relay Timer Controller

A beginner-friendly Arduino Uno project that displays a clock and switches a relay during a configurable daily time window. Three buttons set the clock and the relay's on/off times; a 16x2 LCD shows the current mode and schedule.

## Features

- Set the displayed time with `SET`, `UP`, and `DOWN` buttons.
- Set a relay start and stop time.
- Display the time, schedule, and relay state on a 16x2 LCD.
- Use an active-low relay output on D13.

## Hardware

- Arduino Uno
- 16x2 HD44780-compatible LCD (parallel interface)
- Three push buttons
- Active-low relay module or a low-voltage test load
- Jumper wires and a suitable power supply

## Wiring

| Component signal | Arduino Uno pin |
| --- | --- |
| LCD RS, Enable, D4–D7 | D2, D3, D4, D5, D6, D7 |
| SET button | D8 |
| UP button | D9 |
| DOWN button | D10 |
| Relay input | D13 |

Buttons use `INPUT_PULLUP`: connect each button between its input pin and GND. Connect LCD power, ground, contrast, and backlight according to its datasheet. Check the relay module's input polarity and power requirements.

## Build and upload

From this folder, run:

```sh
pio run
pio run --target upload
```

The required `LiquidCrystal` library is declared in `platformio.ini`.

## Controls and defaults

Press `SET` to cycle through normal display, clock hour/minute, relay start hour/minute, and relay stop hour/minute. In a setting mode, use `UP` and `DOWN` to change the value.

The initial values in the sketch are:

- Clock: 12:00
- Relay start: 08:00
- Relay stop: 18:00

The start and stop values are stored in the sketch's RAM; they are not saved after power is removed.

## Important limitations

This example has **no real-time clock (RTC)**. Its clock starts from 12:00 after every reset and advances using `millis()`, so it is only a teaching example and will drift over time. The relay comparison is designed for a same-day schedule where the start time is earlier than the stop time; overnight schedules are not supported as written.

Do not use this timer as the sole control for heating, pumps, or other hazardous equipment. Mains-voltage wiring must be properly isolated and handled by a qualified person.
