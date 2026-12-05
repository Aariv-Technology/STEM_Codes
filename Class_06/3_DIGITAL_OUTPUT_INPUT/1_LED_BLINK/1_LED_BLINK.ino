const int LED = 13;  // LED connected to pin 13

void setup() {
  pinMode(LED, OUTPUT);  // Set LED pin as output
}

void loop() {
  digitalWrite(LED, HIGH);  // Turn LED ON
  delay(1000);              // Wait 1 second
  digitalWrite(LED, LOW);   // Turn LED OFF
  delay(1000);              // Wait 1 second
}

