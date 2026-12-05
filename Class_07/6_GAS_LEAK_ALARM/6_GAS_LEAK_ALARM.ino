const int MQ2_PIN   = A0;  // Gas sensor analog pin
const int GREEN_LED = 7;   // Safe indicator
const int RED_LED   = 8;   // Danger indicator
const int BUZZER    = 9;   // Buzzer pin

const int GAS_THRESHOLD = 400;  // Adjust based on sensor calibration

void setup() {
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED,   OUTPUT);
  pinMode(BUZZER,    OUTPUT);
  Serial.begin(9600);
  Serial.println("Gas Sensor Ready!");
}

void loop() {
  int gasValue = analogRead(MQ2_PIN);  // Read gas level

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  if (gasValue >= GAS_THRESHOLD) {
    // ── Gas Detected ────────────────
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED,   HIGH);  // Red ON
    digitalWrite(BUZZER,    HIGH);  // Buzzer ON
    Serial.println("WARNING! Gas Detected!");
  } else {
    // ── Air is Safe ─────────────────
    digitalWrite(GREEN_LED, HIGH);  // Green ON
    digitalWrite(RED_LED,   LOW);
    digitalWrite(BUZZER,    LOW);   // Buzzer OFF
    Serial.println("Safe");
  }

  delay(500);  // Check every 500 ms
}

