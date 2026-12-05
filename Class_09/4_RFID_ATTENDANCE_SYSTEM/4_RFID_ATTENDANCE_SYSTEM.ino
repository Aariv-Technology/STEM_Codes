#include <WiFi.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "time.h"

// ================= WIFI =================
const char* ssid     = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// ================= OLED =================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ================= RFID =================
#define SS_PIN  5
#define RST_PIN 2
MFRC522 rfid(SS_PIN, RST_PIN);

// ================= BUTTON =================
#define BUTTON_PIN 4

// ================= TIME =================
const char* ntpServer        = "pool.ntp.org";
const long gmtOffset_sec     = 19800;  // IST +5:30
const int daylightOffset_sec = 0;

// ================= STUDENT DATABASE =================
#define MAX_STUDENTS 20

struct Student {
  String uid;
  String name;
  bool inside;
};
Student students[MAX_STUDENTS];
int studentCount = 0;
bool registerMode = false;
bool lastButtonState = HIGH;

// =====================================================
void showMessage(String line1, String line2) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 15);
  display.println(line1);
  display.setCursor(0, 35);
  display.println(line2);
  display.display();
}

String getTimeString() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 100)) {
    return "No Time";
  }
  char timeStringBuff[20];
  strftime(timeStringBuff, sizeof(timeStringBuff), "%I:%M %p", &timeinfo);
  return String(timeStringBuff);
}

// =====================================================
void registerStudent(String uid) {
  // CHECK CAPACITY
  if (studentCount >= MAX_STUDENTS) {
    showMessage("Database Full", "Max 20 Students");
    Serial.println("Database Full (Max 20 Students)");
    delay(2000);
    return;
  }

  // CHECK DUPLICATE
  for (int i = 0; i < studentCount; i++) {
    if (students[i].uid == uid) {
      showMessage("Already", "Registered");
      Serial.println("Card Already Registered");
      delay(2000);
      return;
    }
  }

  // NEW CARD
  display.clearDisplay();
  display.setCursor(0, 10);
  display.println("New Card");
  display.setCursor(0, 30);
  display.println("Enter Name");
  display.display();
  Serial.println("Enter Name in Serial Monitor:");

  while (Serial.available() == 0) {
    delay(10);  // Feed ESP32 watchdog while waiting for Serial input
  }

  String name = Serial.readStringUntil('\n');
  name.trim();
  if (name.length() == 0) {
    name = "Student_" + String(studentCount + 1);
  }

  students[studentCount].uid = uid;
  students[studentCount].name = name;
  students[studentCount].inside = false;
  studentCount++;

  showMessage("Registered", name);
  Serial.println("Registration Success");
  delay(2000);
  showMessage("REGISTER MODE", "Scan Card");
}

// =====================================================
void attendance(String uid) {
  for (int i = 0; i < studentCount; i++) {
    if (students[i].uid == uid) {
      String currentTime = getTimeString();
      display.clearDisplay();
      display.setCursor(0, 5);
      display.println(students[i].name);

      if (!students[i].inside) {
        students[i].inside = true;
        display.setCursor(0, 25);
        display.println("IN");
        Serial.print(students[i].name);
        Serial.print(" - IN - ");
        Serial.println(currentTime);
      } else {
        students[i].inside = false;
        display.setCursor(0, 25);
        display.println("OUT");
        Serial.print(students[i].name);
        Serial.print(" - OUT - ");
        Serial.println(currentTime);
      }

      display.setCursor(0, 45);
      display.println(currentTime);
      display.display();
      delay(3000);
      showMessage("ATTENDANCE", "Scan Card");
      return;
    }
  }

  // UNKNOWN CARD
  showMessage("Unknown Card", "Not Registered");
  Serial.println("Unknown Card");
  delay(2000);
  showMessage("ATTENDANCE", "Scan Card");
}

// =====================================================
void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // OLED START
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED FAILED");
    while (1)
      ;
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  showMessage("RFID Attendance", "Connecting WiFi");

  // WIFI CONNECT
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");
  showMessage("WiFi Connected", "Syncing Time");

  // TIME
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  // RFID
  SPI.begin();
  rfid.PCD_Init();
  delay(1000);
  showMessage("System Ready", "Press Button");
}

// =====================================================
void loop() {
  // ================= BUTTON =================
  bool buttonState = digitalRead(BUTTON_PIN);
  if (lastButtonState == HIGH && buttonState == LOW) {
    registerMode = !registerMode;
    if (registerMode) {
      showMessage("REGISTER MODE", "Scan Card");
    } else {
      showMessage("ATTENDANCE", "Scan Card");
    }
    delay(300);
  }
  lastButtonState = buttonState;

  // ================= RFID CHECK =================
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }
  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      uid += "0";
    }
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  Serial.print("Card UID: ");
  Serial.println(uid);

  // ================= MODES =================
  if (registerMode) {
    registerStudent(uid);
  } else {
    attendance(uid);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

