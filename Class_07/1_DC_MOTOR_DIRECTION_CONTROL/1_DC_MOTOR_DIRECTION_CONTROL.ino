// L298N Motor Driver Pin Definitions
// Motor A (Left Motor)
const int IN1 = 6;  // Direction Pin 1 - Motor A
const int IN2 = 7;  // Direction Pin 2 - Motor A

// Motor B (Right Motor)
const int IN3 = 8;  // Direction Pin 3 - Motor B
const int IN4 = 9;  // Direction Pin 4 - Motor B

const int DURATION = 5000;  // 5 seconds in milliseconds

// ── Helper Functions ──────────────────────────────────────

void motorA_Clockwise() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

void motorA_AntiClockwise() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
}

void motorB_Clockwise() {
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void motorB_AntiClockwise() {
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ── Setup ─────────────────────────────────────────────────

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);
  Serial.println("Motor Control Started");
}

// ── Main Loop ─────────────────────────────────────────────

void loop() {
  // Step 1: Both motors CLOCKWISE for 5 sec
  Serial.println("Step 1: Both Clockwise");
  motorA_Clockwise();
  motorB_Clockwise();
  delay(DURATION);

  // Step 2: Both motors ANTI-CLOCKWISE for 5 sec
  Serial.println("Step 2: Both Anti-Clockwise");
  motorA_AntiClockwise();
  motorB_AntiClockwise();
  delay(DURATION);

  // Step 3: Motor A CLOCKWISE, Motor B ANTI-CLOCKWISE for 5 sec
  Serial.println("Step 3: A-Clockwise | B-Anti-Clockwise");
  motorA_Clockwise();
  motorB_AntiClockwise();
  delay(DURATION);

  // Step 4: Motor A ANTI-CLOCKWISE, Motor B CLOCKWISE for 5 sec
  Serial.println("Step 4: A-Anti-Clockwise | B-Clockwise");
  motorA_AntiClockwise();
  motorB_Clockwise();
  delay(DURATION);

  // Brief stop before repeating
  stopMotors();
  delay(2000);
}

