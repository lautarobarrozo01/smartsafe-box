/*
Filename: esp32s3_rfid_reader_uid.ino  
Description: Reads RFID card using MFRC522 module and prints UID via Serial Monitor on ESP32-S3 DevKit-N16R8  
Author: www.oceanlabz.in  
Modified: 1/4/2025
*/
  
#include <SPI.h>
#include <MFRC522.h>
  
// Recommended SPI Pins for ESP32-S3 (can be changed)
#define RST_PIN 9    // Reset pin for MFRC522
#define SS_PIN 10      // SDA / Slave Select (adjusted to avoid default I2C pins 20/21)
  
MFRC522 mfrc522(SS_PIN, RST_PIN);  // Create MFRC522 instance
  
void setup() {
  Serial.begin(115200);
  delay(1000);
    
  SPI.begin(36, 37, 35, 10);  // SCLK=36, MISO=37, MOSI=35, SS=10
  mfrc522.PCD_Init();
    
  Serial.println("Place your RFID card near the reader.");
}
  
void loop() {
  if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
    Serial.print("UID tag: ");
    for (byte i = 0; i < mfrc522.uid.size; i++) {
      Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
      Serial.print(mfrc522.uid.uidByte[i], HEX);
      Serial.print(" ");
    }
    Serial.println();
    mfrc522.PICC_HaltA();  // Stop reading this card
    mfrc522.PCD_StopCrypto1();  // Stop encryption (recommended cleanup)
  }
}
