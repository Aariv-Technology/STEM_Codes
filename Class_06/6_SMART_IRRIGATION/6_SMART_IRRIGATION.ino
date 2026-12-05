// ── Pins ──────────────────────────────────────────────────
const int SOIL_PIN = A0;  // Soil moisture sensor
const int RELAY_PIN = 7;  // Relay (controls pump, active-LOW)

// ── Thresholds ────────────────────────────────────────────
const int PUMP_ON_THRESHOLD = 20;   // Pump ON if moisture <= 20%
const int PUMP_OFF_THRESHOLD = 80;  // Pump OFF if moisture >= 80%

void setup() {
  pinMode(SOIL_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);  // Pump OFF at start
  Serial.begin(9600);
  Serial.println("Smart Irrigation Ready!");
}

void loop() {
  int soilValue = analogRead(SOIL_PIN);            // Raw value 0-1023
  int moisture = map(soilValue, 1023, 0, 0, 100);  // Convert to %
  moisture = constrain(moisture, 0, 100);

  Serial.print("Moisture: ");
  Serial.print(moisture);
  Serial.println("%");

  if (moisture <= PUMP_ON_THRESHOLD) {
    digitalWrite(RELAY_PIN, LOW);   // Pump ON
    Serial.println("Soil DRY — Pump ON");
  } else if (moisture >= PUMP_OFF_THRESHOLD) {
    digitalWrite(RELAY_PIN, HIGH);  // Pump OFF
    Serial.println("Soil WET — Pump OFF");
  }

  // Between 20% and 80% — pump stays in previous state (hysteresis)
  delay(1000);
}

