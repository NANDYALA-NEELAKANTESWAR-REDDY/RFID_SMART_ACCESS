# SPI RFID Smart Access

An Arduino Uno RFID access-control demo using an MFRC522 reader. Authorized card UIDs turn on the blue LED; other cards turn on the red LED and buzzer. The circuit is set up for Wokwi simulation.

## Hardware and wiring

| Component | Arduino Uno |
| --- | --- |
| MFRC522 SDA / SS | D10 |
| MFRC522 SCK | D13 |
| MFRC522 MOSI | D11 |
| MFRC522 MISO | D12 |
| MFRC522 RST | D9 |
| MFRC522 3.3V | 3.3V |
| MFRC522 GND | GND |
| Blue LED | D6 (through a series resistor) |
| Red LED | D7 (through a series resistor) |
| Buzzer signal | D8 |
| Buzzer GND | GND |

See [`diagram.json`](diagram.json) for the Wokwi wiring diagram and [`circuit.png`](circuit.png) for the circuit image. Power the MFRC522 from **3.3V**, not 5V.

## Requirements

- Arduino Uno or a compatible board
- MFRC522 RFID reader and RFID cards/tags
- The `MFRC522` library (listed in [`libraries.txt`](libraries.txt))
- Arduino IDE, or Wokwi for simulation

## Run

1. Open `sketch.ino` in the Arduino IDE, or open this project in Wokwi.
2. Install the **MFRC522** library if it is not already installed.
3. Select **Arduino Uno** as the board and upload the sketch, or start the Wokwi simulation.
4. Open the Serial Monitor at **9600 baud** and scan a card.

The sketch prints each scanned UID and whether access was granted or denied.

## Configure authorized cards

Edit `authorizedUID` near the top of `sketch.ino` to add or remove card UIDs:

```cpp
String authorizedUID[] = {"11223344", "55667788", "04112233"};
```

Scan a card and copy the UID printed in the Serial Monitor. UIDs are compared as uppercase hexadecimal strings, with a leading zero retained for bytes below `0x10`.

## Security note

This is a demonstration, not a secure access-control system. Card UIDs are identifiers that may be copied or emulated; do not rely on UID-only checks to protect valuable or sensitive spaces.
