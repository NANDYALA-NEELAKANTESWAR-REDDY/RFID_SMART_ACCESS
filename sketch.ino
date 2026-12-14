#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9
#define BLUE_LED 6
#define RED_LED 7
#define BUZZER 8

MFRC522 rfid(SS_PIN, RST_PIN);
String authorizedUID[]={"11223344","55667788","04112233"};

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  pinMode(BLUE_LED,OUTPUT);
  pinMode(RED_LED,OUTPUT);
  pinMode(BUZZER,OUTPUT);
  Serial.println("RFID Access System ready");
  Serial.println("Scan your card");
}

// Example declaration at top of sketch:
// const String authorizedUID[3] = {"11223344", "55667788", "04112233"};
// const int numAuthorized = sizeof(authorizedUID) / sizeof(authorizedUID[0]);

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  String cardUID = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      cardUID += "0";
    }
    cardUID += String(rfid.uid.uidByte[i], HEX);
  }
  cardUID.toUpperCase();

  Serial.print("Card UID:");
  Serial.println(cardUID);

  bool isAuthorized = false;
  for (int i = 0; i < sizeof(authorizedUID) / sizeof(authorizedUID[0]); i++) {
    if (cardUID.equalsIgnoreCase(authorizedUID[i])) {
      isAuthorized = true;
      break;
    }
  }

  if (isAuthorized) {
    Serial.println("Access Granted");
    digitalWrite(BLUE_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);
    delay(1000);
    digitalWrite(BLUE_LED, LOW);
  } else {
    Serial.println("Access Denied");
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BLUE_LED, LOW);
    digitalWrite(BUZZER, HIGH);
    delay(1000);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}