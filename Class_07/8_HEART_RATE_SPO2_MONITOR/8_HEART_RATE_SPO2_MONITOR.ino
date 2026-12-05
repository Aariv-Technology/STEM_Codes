#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#include <LiquidCrystal_I2C.h>

#define REPORTING_PERIOD_MS 1000  // Update every 1 second

PulseOximeter pox;
LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x27, 16 cols, 2 rows

uint32_t tsLastReport = 0;

// Fires every time a heartbeat is detected
void onBeatDetected() {
  Serial.println("Beat!");
}

void setup() {
  Serial.begin(115200);

  // ── LCD Init ──────────────────────────────────────────
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");

  // ── Sensor Init ───────────────────────────────────────
  Serial.print("Initializing pulse oximeter..");

  if (!pox.begin()) {
    // Sensor not found — stop and show error
    Serial.println("FAILED");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor Failed!");
    lcd.setCursor(0, 1);
    lcd.print("Check wiring!");
    for (;;)
      ;  // Halt
  }

  Serial.println("SUCCESS");

  pox.setIRLedCurrent(MAX30100_LED_CURR_7_6MA);   // Set LED current for accuracy
  pox.setOnBeatDetectedCallback(onBeatDetected);  // Register beat callback

  // Prompt user to place finger
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Place finger on ");
  lcd.setCursor(0, 1);
  lcd.print("sensor...       ");
}

void loop() {
  pox.update();  // Must run continuously — never add delay() here!

  if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
    float bpm = pox.getHeartRate();  // Get BPM (0 = no finger)
    int spo2 = pox.getSpO2();        // Get SpO2 (0 = no finger)

    // ── Print to Serial ───────────────────────────────
    Serial.print("Heart rate: ");
    Serial.print(bpm);
    Serial.print(" bpm / SpO2: ");
    Serial.print(spo2);
    Serial.println("%");

    // ── Update LCD ────────────────────────────────────
    lcd.clear();

    if (bpm == 0 || spo2 == 0) {
      // No valid reading — finger not placed
      lcd.setCursor(0, 0);
      lcd.print("Place finger on ");
      lcd.setCursor(0, 1);
      lcd.print("sensor...       ");
    } else {
      // Valid reading — show BPM and SpO2
      lcd.setCursor(0, 0);
      lcd.print("BPM : ");
      lcd.print((int)bpm);

      lcd.setCursor(0, 1);
      lcd.print("SpO2: ");
      lcd.print(spo2);
      lcd.print("%");
    }

    tsLastReport = millis();  // Reset timer
  }
}

