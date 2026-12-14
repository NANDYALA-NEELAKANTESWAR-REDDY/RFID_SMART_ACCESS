# RFID Smart Access Control

An Arduino Uno example that reads cards with an MFRC522 RFID reader and moves
a servo latch for authorized cards. Unknown cards are denied, and the latch
automatically returns to its locked position after five seconds.

## Hardware

- Arduino Uno (or a compatible 5 V ATmega328P board)
- MFRC522 RFID reader and compatible card/tag
- Servo for a small demonstration latch
- Green and red LEDs, each with a current-limiting resistor (220–330 Ω)
- Optional buzzer
- Breadboard and jumper wires

| Component | Arduino connection |
| --- | --- |
| MFRC522 SDA / SS | D10 |
| MFRC522 SCK | D13 |
| MFRC522 MOSI | D11 |
| MFRC522 MISO | D12 |
| MFRC522 RST | D9 |
| MFRC522 3.3V / GND | 3.3V / GND |
| Servo signal | D3 |
| Green LED anode (through resistor) | D4 |
| Red LED anode (through resistor) | D5 |
| Buzzer positive | D6 |

Connect LED cathodes and buzzer negative to GND. Power the servo from an
appropriate separate 5 V supply rather than the Arduino 3.3 V output, and
connect the supply ground to Arduino GND. Do not power the MFRC522 from 5 V.

## Configure and upload

1. Install the **MFRC522** library (by GithubCommunity) and the Arduino IDE.
   `SPI` and `Servo` are included with the Arduino AVR board package.
2. Read your card's UID using the MFRC522 library's `DumpInfo` example.
3. Open `RFID_SMART_ACCESS.ino` and replace the zero-length entry in
   `AUTHORIZED_CARDS` with your card's UID bytes and UID length. Add more
   entries to that array to authorize additional cards. The default entry
   cannot match a card, so access is denied until you configure an authorized
   UID.
4. Select your board and port in the IDE, then upload the sketch.
5. Adjust `LOCKED_ANGLE` and `UNLOCKED_ANGLE` to match your latch mechanism.
   The sketch starts locked and unlocks for five seconds after an authorized
   card is read.

The serial monitor runs at 9600 baud and reports access decisions. The red LED
and buzzer indicate a denied card; the green LED indicates that the latch is
unlocked.

## Security note

This is a hobby demonstration, not a secure door-access system. UID-only
authorization can be copied or emulated, and a hobby servo is not a rated
door lock. Do not use this design to protect valuables or as a life-safety
device. Use a properly rated access-control system for real installations.