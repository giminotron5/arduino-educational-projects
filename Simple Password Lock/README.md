# Simple Arduino Password Lock with Keypad and LCD

This beginner Arduino Uno example reads a four-digit password from a **4x4 matrix keypad**, displays masked input and status messages on a **16x2 LCD**, and briefly activates an output when the password is correct.

## Features

- Read numeric keys from a 4x4 keypad.
- Mask entered digits on the LCD.
- Compare four entered digits with a password stored in the sketch.
- Drive the output on D13 for one second after a successful entry.

## Hardware

- Arduino Uno
- 4x4 matrix keypad
- 16x2 HD44780-compatible LCD (parallel interface)
- Relay module or low-voltage indicator connected to D13
- Jumper wires and a suitable power supply

## Wiring

### Keypad

| Keypad connection | Arduino Uno pin |
| --- | --- |
| Row 1–4 | D5, D4, D3, D2 |
| Column 1–4 | D9, D8, D7, D6 |

### LCD

| LCD signal | Arduino Uno pin |
| --- | --- |
| RS | A0 |
| Enable | A1 |
| D4–D7 | A2, A3, A4, A5 |

Connect LCD power, ground, contrast, and backlight according to the display module's datasheet. The sketch does not use LCD I2C.

### Lock output

The output is D13. The example drives it **LOW for one second** when access is granted and keeps it HIGH otherwise. Check your relay module's input polarity before connecting it.

## Build and upload

From this folder, run:

```sh
pio run
pio run --target upload
```

The required `Keypad` and `LiquidCrystal` libraries are declared in `platformio.ini`.

## Change the example password

The sketch's default password is `1234`. Change the `password` value in `src/main.cpp` before uploading:

```cpp
char password[] = "1234";
```

The code currently accepts digits only and checks the password after four digits have been entered.

## Security limitations

This is a classroom demonstration, not a secure door lock. The password is stored in the source code, there is no lockout or tamper protection, and the output is directly controlled by the board. Do not use it to protect valuable property or as a life-safety system.
