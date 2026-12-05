#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>

// OLED Settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// RFID Pins
#define SS_PIN 10
#define RST_PIN 9
MFRC522 rfid(SS_PIN, RST_PIN);

// Servo
Servo gateServo;

// Pins
const int buttonPin = 2;
const int servoPin  = 6;

// Variables
bool registerMode = false;
bool lastButtonState = HIGH;

// Store One RFID Card UID
String savedUID = "";

void setup() {
  Serial.begin(9600);

  pinMode(buttonPin, INPUT_PULLUP);

  gateServo.attach(servoPin);
  gateServo.write(0);

  SPI.begin();
  rfid.PCD_Init();

  // OLED Start
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED init failed"));
    while (1)
      ;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(10, 20);
  display.println(F("RFID GATE SYSTEM"));
  display.display();

  delay(2000);
}

void loop() {
  // Button Press for Mode Change
  bool buttonState = digitalRead(buttonPin);

  if (buttonState == LOW && lastButtonState == HIGH) {
    registerMode = !registerMode;

    display.clearDisplay();
    display.setCursor(0, 0);

    if (registerMode) {
      display.println(F("MODE: REGISTER"));
    } else {
      display.println(F("MODE: SCAN"));
    }

    display.display();
    delay(300);
  }

  lastButtonState = buttonState;

  // Wait for RFID Card
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  // Read UID with consistent zero-padded 2-digit hex bytes
  String cardUID = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      cardUID += "0";
    }
    cardUID += String(rfid.uid.uidByte[i], HEX);
  }
  cardUID.toUpperCase();

  Serial.println(cardUID);

  // REGISTER MODE
  if (registerMode) {
    savedUID = cardUID;

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("CARD REGISTERED"));
    display.setCursor(0, 20);
    display.println(cardUID);
    display.display();
  }
  // SCAN MODE
  else {
    display.clearDisplay();
    display.setCursor(0, 0);

    if (cardUID == savedUID && savedUID != "") {
      display.println(F("ACCESS GRANTED"));
      display.setCursor(0, 20);
      display.println(cardUID);
      display.display();

      // Open Gate
      gateServo.write(90);
      delay(3000);

      // Close Gate
      gateServo.write(0);
    } else {
      display.println(F("ACCESS DENIED"));
      display.setCursor(0, 20);
      display.println(cardUID);
      display.display();
    }
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

