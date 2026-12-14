# Beginner Arduino Projects: Relay, Remote Control, RFID, and Password Lock

A collection of six small Arduino Uno projects for learning embedded programming, digital inputs and outputs, displays, wireless receivers, and relay control. Each project is kept in its own folder and includes its PlatformIO configuration and Arduino source code.

## Projects

| Project | What it demonstrates |
| --- | --- |
| [Simple IR Remote Relay Control](./Simple%20IR%20Remote%20Relay%20Control/README.md) | Controlling nine relays with an infrared remote and a 7-segment display |
| [Simple Password Lock](./Simple%20Password%20Lock/README.md) | Keypad password entry, LCD feedback, and an output for a lock or relay |
| [Simple Relay Timer Controller](./Simple%20Relay%20Timer%20Controller/README.md) | Setting a daily relay schedule with buttons and a 16x2 LCD |
| [Simple RF Remote Control](./Simple%20RF%20Remote%20Control/README.md) | Receiving 315/433 MHz-style remote codes and switching four relay channels |
| [Simple RFID Access Control](./Simple%20RFID%20Access%20Control/README.md) | Reading an MFRC522 card UID and briefly activating an output |
| [Simple SMS Relay Controller](./Simple%20SMS%20Relay%20Controller/README.md) | Receiving SMS commands with a SIM800L GSM module |

These are intentionally small educational examples, not production access-control or safety systems. Read each project's wiring and limitations before connecting hardware.

## Getting started

Most projects target an **Arduino Uno** and use [PlatformIO](https://platformio.org/). Install PlatformIO Core or the PlatformIO IDE extension, open a project folder, and build it with:

```sh
pio run
```

Upload to a connected board with:

```sh
pio run --target upload
```

The sketches are also included under each project's `product/Arduino/` folder. Library requirements are listed in that project's `platformio.ini`; the SMS project includes its small GSM helper library locally.

## Important safety and security notes

- Relay modules may switch hazardous voltages. Keep mains wiring enclosed and isolated; use qualified help where needed. Test with low-voltage loads first.
- The password, RF codes, and RFID UID in these examples are fixed in the source. They are demonstrations, not authentication secrets.
- Wireless remotes and RFID card UIDs can be copied or replayed. Do not rely on these projects to secure property or people.
- GSM modules need a suitable, stable power supply. Follow the specific module's power and logic-level requirements.

## License

No license is currently specified. Please contact the author before reusing or redistributing the code.
