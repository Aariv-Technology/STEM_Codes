#include <Servo.h>

// ── Pin Definitions ───────────────────────────────────────
const int POT_PIN   = A0;  // Potentiometer analog input
const int SERVO_PIN = 9;   // Servo signal pin (PWM)

// ── Objects ───────────────────────────────────────────────
Servo myServo;

// ── Variables ─────────────────────────────────────────────
int potValue  = 0;   // Raw ADC value (0 - 1023)
int angle     = 0;   // Mapped servo angle (0 - 180 deg)
int lastAngle = -1;  // Tracks last angle to avoid redundant writes

// ── Setup ─────────────────────────────────────────────────
void setup() {
  myServo.attach(SERVO_PIN);
  Serial.begin(9600);
  Serial.println("Servo Pot Control Ready!");
}

// ── Main Loop ─────────────────────────────────────────────
void loop() {
  potValue = analogRead(POT_PIN);                  // Read pot (0-1023)
  angle    = map(potValue, 0, 1023, 0, 180);       // Map to 0-180 deg
  angle    = constrain(angle, 0, 180);             // Safety clamp

  if (angle != lastAngle) {                        // Only update on change
    myServo.write(angle);
    lastAngle = angle;

    Serial.print("Pot: ");
    Serial.print(potValue);
    Serial.print("  |  Angle: ");
    Serial.print(angle);
    Serial.println(" deg");
  }

  delay(15);  // Small delay for servo to settle
}

