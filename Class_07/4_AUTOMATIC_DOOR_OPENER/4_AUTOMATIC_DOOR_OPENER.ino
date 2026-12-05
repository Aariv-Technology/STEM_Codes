#include <Servo.h>

// ── Pins ──────────────────────────────────────────────────
const int TRIG_PIN = 9;   // Ultrasonic trigger pin
const int ECHO_PIN = 10;  // Ultrasonic echo pin
const int SERVO_PIN = 6;  // Servo signal pin

Servo doorServo;

// ── Get distance in cm (returns 0 on timeout) ─────────────
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);  // Send sound pulse
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);  // Measure echo time (30 ms timeout)
  if (duration == 0) {
    return 0;
  }
  long distance = duration * 0.0343 / 2;  // Convert to cm
  return distance;
}

// ── Setup ─────────────────────────────────────────────────
void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  doorServo.attach(SERVO_PIN);
  doorServo.write(0);  // Keep door closed at start
  Serial.begin(9600);
}

// ── Main Loop ─────────────────────────────────────────────
void loop() {
  long distance = getDistance();  // Read distance

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance <= 20) {  // Person within 20 cm
    doorServo.write(90);                 // Open door
    Serial.println("Door OPEN");
    delay(3000);                         // Wait 3 seconds
    doorServo.write(0);                  // Close door
    Serial.println("Door CLOSED");
  }

  delay(100);  // Check every 100 ms
}

