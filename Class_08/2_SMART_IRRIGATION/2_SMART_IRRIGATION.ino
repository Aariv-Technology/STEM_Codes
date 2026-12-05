#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SoftwareSerial.h>

// OLED Display Settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Bluetooth Pins
SoftwareSerial BT(2, 3);  // RX, TX

// Pin Definitions
const int soilPin  = A0;
const int relayPin = 7;  // Active-LOW relay

// Variables
int soilValue = 0;
int moisturePercent = 0;
bool motorState = false;
bool manualOverride = false;  // Prevents auto-mode from immediately overwriting BT commands

void setup() {
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH);  // Pump OFF initially

  Serial.begin(9600);
  BT.begin(9600);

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
  display.println(F("SMART IRRIGATION"));
  display.display();
  delay(2000);
}

void loop() {
  // Read Soil Sensor
  soilValue = analogRead(soilPin);

  // Convert to percentage (0 - 100%)
  moisturePercent = map(soilValue, 1023, 0, 0, 100);
  moisturePercent = constrain(moisturePercent, 0, 100);

  // Bluetooth Manual Control ('1'=ON, '0'=OFF, 'A'=Return to Auto)
  while (BT.available()) {
    char data = BT.read();

    if (data == '1') {
      manualOverride = true;
      digitalWrite(relayPin, LOW);
      motorState = true;
    } else if (data == '0') {
      manualOverride = true;
      digitalWrite(relayPin, HIGH);
      motorState = false;
    } else if (data == 'A' || data == 'a') {
      manualOverride = false;
    }
  }

  // Automatic Control (runs when not overridden manually via Bluetooth)
  if (!manualOverride) {
    if (moisturePercent < 20) {
      digitalWrite(relayPin, LOW);
      motorState = true;
    } else if (moisturePercent > 80) {
      digitalWrite(relayPin, HIGH);
      motorState = false;
    }
  }

  // Serial Monitor
  Serial.print(F("Moisture: "));
  Serial.print(moisturePercent);
  Serial.print(F("% | Mode: "));
  Serial.println(manualOverride ? F("MANUAL") : F("AUTO"));

  // OLED Display
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("SMART IRRIGATION"));

  display.setCursor(0, 20);
  display.print(F("Moisture: "));
  display.print(moisturePercent);
  display.println(F("%"));

  display.setCursor(0, 35);
  display.println(motorState ? F("Motor : ON") : F("Motor : OFF"));

  display.setCursor(0, 50);
  display.println(manualOverride ? F("Mode  : MANUAL") : F("Mode  : AUTO"));

  display.display();

  delay(500);
}

