const int LED = 13;    // LED pin
const int BUTTON = 2;  // Push button pin

void setup() {
  pinMode(LED, OUTPUT);
  pinMode(BUTTON, INPUT_PULLUP);  // Internal pull-up; no external resistor needed
}

void loop() {
  if (digitalRead(BUTTON) == LOW) {  // Button pressed
    digitalWrite(LED, HIGH);         // LED ON
  } else {
    digitalWrite(LED, LOW);          // LED OFF
  }
}

