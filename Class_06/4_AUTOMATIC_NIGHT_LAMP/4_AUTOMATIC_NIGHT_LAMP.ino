const int LDR = A0;  // LDR voltage divider analog pin
const int LED = 13;  // LED pin

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(LDR, INPUT);
  Serial.begin(9600);
}

void loop() {
  int ldrValue = analogRead(LDR);  // Read light level (0-1023)

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  if (ldrValue > 512) {       // Dark — above threshold
    digitalWrite(LED, HIGH);  // LED ON
  } else {                    // Bright — below threshold
    digitalWrite(LED, LOW);   // LED OFF
  }

  delay(200);
}

