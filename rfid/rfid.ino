#include <SPI.h>
#include <MFRC522.h>

// Chân VSPI chuẩn của ESP32
const int RFID_SCK_PIN  = 18;
const int RFID_MISO_PIN = 19;
const int RFID_MOSI_PIN = 23;
const int RFID_SS_PIN   = 5;   // SDA / SS
const int RFID_RST_PIN  = 27;

MFRC522 mfrc522(RFID_SS_PIN, RFID_RST_PIN);

void setup() {
    Serial.begin(115200);
    delay(500);

    pinMode(RFID_SS_PIN, OUTPUT);
    digitalWrite(RFID_SS_PIN, HIGH);
    pinMode(RFID_RST_PIN, OUTPUT);
    digitalWrite(RFID_RST_PIN, HIGH);

    SPI.begin(RFID_SCK_PIN, RFID_MISO_PIN, RFID_MOSI_PIN, RFID_SS_PIN);
    delay(50);

    mfrc522.PCD_Init();
    delay(50);

    Serial.println("=== TEST RFID RC522 ===");
    mfrc522.PCD_DumpVersionToSerial();
    Serial.println("Hay dua the lai gan dau doc...");
}

void loop() {
    if (!mfrc522.PICC_IsNewCardPresent()) return;
    if (!mfrc522.PICC_ReadCardSerial()) return;

    Serial.print("UID the (");
    Serial.print(mfrc522.uid.size);
    Serial.print(" byte): ");

    for (byte i = 0; i < mfrc522.uid.size; i++) {
        if (mfrc522.uid.uidByte[i] < 0x10) Serial.print("0");
        Serial.print(mfrc522.uid.uidByte[i], HEX);
        if (i < mfrc522.uid.size - 1) Serial.print(" ");
    }
    Serial.println();

    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
    delay(500);
}