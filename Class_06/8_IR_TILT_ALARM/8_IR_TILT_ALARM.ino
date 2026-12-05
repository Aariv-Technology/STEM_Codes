// ── Pins ──────────────────────────────────────────────────
const int IR_PIN = 2;    // IR sensor pin
const int TILT_PIN = 3;  // Tilt sensor pin
const int BUZZ_PIN = 8;  // Buzzer pin

void setup() {
  pinMode(IR_PIN, INPUT);
  pinMode(TILT_PIN, INPUT);
  pinMode(BUZZ_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("Alarm System Ready!");
}

void loop() {
  int irValue = digitalRead(IR_PIN);      // LOW = object detected
  int tiltValue = digitalRead(TILT_PIN);  // HIGH = tilted

  Serial.print("IR: ");
  Serial.print(irValue);
  Serial.print("  Tilt: ");
  Serial.println(tiltValue);

  if (irValue == LOW || tiltValue == HIGH) {
    // ── Alarm Triggered ───────────────────────────────
    digitalWrite(BUZZ_PIN, HIGH);  // Buzzer ON

    if (irValue == LOW) {
      Serial.println("ALERT! Object Detected by IR!");
    }
    if (tiltValue == HIGH) {
      Serial.println("ALERT! Tilt Detected!");
    }
  } else {
    // ── All Clear ─────────────────────────────────────
    digitalWrite(BUZZ_PIN, LOW);   // Buzzer OFF
    Serial.println("Safe...");
  }

  delay(100);
}

