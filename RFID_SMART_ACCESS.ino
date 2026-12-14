#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

const byte RFID_SS_PIN = 10;
const byte RFID_RST_PIN = 9;
const byte SERVO_PIN = 3;
const byte GREEN_LED_PIN = 4;
const byte RED_LED_PIN = 5;
const byte BUZZER_PIN = 6;

const byte LOCKED_ANGLE = 0;
const byte UNLOCKED_ANGLE = 90;
const unsigned long UNLOCK_DURATION_MS = 5000;
const unsigned long DENIED_INDICATOR_MS = 250;

struct AuthorizedCard {
  byte uid[10];
  byte size;
};

// Replace the zero-length entry with the UID of an authorized card.
const AuthorizedCard AUTHORIZED_CARDS[] = {
  {{0x00}, 0}
};
const byte AUTHORIZED_CARD_COUNT =
    sizeof(AUTHORIZED_CARDS) / sizeof(AUTHORIZED_CARDS[0]);

MFRC522 reader(RFID_SS_PIN, RFID_RST_PIN);
Servo lockServo;

bool doorUnlocked = false;
unsigned long unlockDeadline = 0;
unsigned long deniedDeadline = 0;

bool isAuthorized(const MFRC522::Uid &uid) {
  for (byte cardIndex = 0; cardIndex < AUTHORIZED_CARD_COUNT; cardIndex++) {
    const AuthorizedCard &card = AUTHORIZED_CARDS[cardIndex];
    if (uid.size != card.size) {
      continue;
    }

    bool matches = true;
    for (byte i = 0; i < uid.size; i++) {
      if (uid.uidByte[i] != card.uid[i]) {
        matches = false;
        break;
      }
    }
    if (matches) {
      return true;
    }
  }
  return false;
}

void lockDoor() {
  lockServo.write(LOCKED_ANGLE);
  digitalWrite(GREEN_LED_PIN, LOW);
  doorUnlocked = false;
  Serial.println(F("Door locked"));
}

void grantAccess() {
  lockServo.write(UNLOCKED_ANGLE);
  digitalWrite(GREEN_LED_PIN, HIGH);
  digitalWrite(RED_LED_PIN, LOW);
  doorUnlocked = true;
  unlockDeadline = millis() + UNLOCK_DURATION_MS;
  Serial.println(F("Access granted"));
}

void denyAccess() {
  digitalWrite(RED_LED_PIN, HIGH);
  deniedDeadline = millis() + DENIED_INDICATOR_MS;
  tone(BUZZER_PIN, 1000, DENIED_INDICATOR_MS);
  Serial.println(F("Access denied"));
}

void setup() {
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);

  Serial.begin(9600);
  SPI.begin();
  reader.PCD_Init();

  lockServo.attach(SERVO_PIN);
  lockServo.write(LOCKED_ANGLE);
  Serial.println(F("RFID access control ready"));
}

void loop() {
  if (reader.PICC_IsNewCardPresent() && reader.PICC_ReadCardSerial()) {
    if (isAuthorized(reader.uid)) {
      grantAccess();
    } else {
      denyAccess();
    }
    reader.PICC_HaltA();
    reader.PCD_StopCrypto1();
  }

  if (doorUnlocked && (long)(millis() - unlockDeadline) >= 0) {
    lockDoor();
  }
  if (digitalRead(RED_LED_PIN) == HIGH &&
      (long)(millis() - deniedDeadline) >= 0) {
    digitalWrite(RED_LED_PIN, LOW);
  }
}
