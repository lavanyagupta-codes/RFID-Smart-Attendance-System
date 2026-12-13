
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// RFID PINS
#define SS_PIN 10
#define RST_PIN 9

// OUTPUT PINS
#define GREEN_LED 6
#define RED_LED 7
#define BUZZER 8

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// STUDENT DATABASE
struct Student {
  String cardID;
  String name;
};

Student students[] = {
  {"62 8A 9C 5C", "EVA KARIA"},
  {"21 AA 13 07", "LAVANYA GUPTA"},
  {"F6 29 F0 05", "TANUJA KISHNANI"}
};

const int studentCount = sizeof(students) / sizeof(students[0]);

String lastUID = "";
unsigned long lastScanTime = 0;

// WELCOME SCREEN
void showWelcome() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("RFID ATTENDANCE");
  lcd.setCursor(0, 1);
  lcd.print("Scan Your Card");
}

// BUZZER
void beep(int duration) {
  digitalWrite(BUZZER, HIGH);
  delay(duration);
  digitalWrite(BUZZER, LOW);
}

// SETUP
void setup() {

  Serial.begin(9600);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  SPI.begin();
  rfid.PCD_Init();

  lcd.init();
  lcd.backlight();

  Serial.println("==============================");
  Serial.println("RFID ATTENDANCE SYSTEM");
  Serial.print("RC522 Version: 0x");
  Serial.println(rfid.PCD_ReadRegister(rfid.VersionReg), HEX);
  Serial.println("System Ready!");
  Serial.println("Scan your RFID card...");

  showWelcome();
}

// MAIN LOOP
void loop() {

  if (!rfid.PICC_IsNewCardPresent()) return;

  if (!rfid.PICC_ReadCardSerial()) return;

  // READ UID
  String cardID = "";

  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {
      cardID += "0";
    }

    cardID += String(rfid.uid.uidByte[i], HEX);

    if (i < rfid.uid.size - 1) {
      cardID += " ";
    }
  }

  cardID.toUpperCase();

  // PREVENT RAPID REPEATED SCANS
  if (cardID == lastUID && millis() - lastScanTime < 3000) {
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
    return;
  }

  lastUID = cardID;
  lastScanTime = millis();

  Serial.println("Card UID: " + cardID);

  // TURN OFF INDICATORS
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  bool found = false;

  // CHECK STUDENT DATABASE
  for (int i = 0; i < studentCount; i++) {

    if (cardID == students[i].cardID) {

      found = true;

      String studentName = students[i].name;

      // LCD DISPLAY
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(studentName);

      lcd.setCursor(0, 1);
      lcd.print("PRESENT!");

      // GREEN LED
      digitalWrite(GREEN_LED, HIGH);

      // BUZZER
      beep(200);

      Serial.println("Student: " + studentName);
      Serial.println("Status: PRESENT");

      delay(2000);

      digitalWrite(GREEN_LED, LOW);

      break;
    }
  }

  // UNKNOWN CARD
  if (!found) {

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Unknown Card");

    lcd.setCursor(0, 1);
    lcd.print("Access Denied");

    digitalWrite(RED_LED, HIGH);

    beep(700);

    Serial.println("Student: UNKNOWN");
    Serial.println("Status: UNAUTHORIZED");

    delay(2000);

    digitalWrite(RED_LED, LOW);
  }

  showWelcome();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(500);
}
