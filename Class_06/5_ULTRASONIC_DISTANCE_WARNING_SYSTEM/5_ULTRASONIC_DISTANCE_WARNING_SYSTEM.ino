const int TRIG = 9;   // Ultrasonic trigger pin
const int ECHO = 10;  // Ultrasonic echo pin
const int BUZZ = 8;   // Buzzer pin

// Get distance in cm (returns 0 on timeout)
long getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);  // 30 ms timeout (~5 m max)
  if (duration == 0) {
    return 0;
  }
  return duration * 0.0343 / 2;  // Convert to cm
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZ, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  long distance = getDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance <= 30) {
    // Map distance to beep delay: closer = faster beep, farther = slower beep
    int beepDelay = map(distance, 1, 30, 10, 1000);

    digitalWrite(BUZZ, HIGH);  // Beep ON
    delay(50);                 // Beep duration
    digitalWrite(BUZZ, LOW);   // Beep OFF
    delay(beepDelay);          // Gap between beeps
  } else {
    digitalWrite(BUZZ, LOW);   // No beep if far away or out of range
    delay(100);
  }
}

