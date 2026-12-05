const int POT_PIN = A0;  // Potentiometer pin
const int LED_PIN = 9;   // LED pin (PWM)

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(POT_PIN, INPUT);
  Serial.begin(9600);
}

void loop() {
  int potValue = analogRead(POT_PIN);               // Read pot (0-1023)
  int brightness = map(potValue, 0, 1023, 0, 255);  // Convert to PWM range

  analogWrite(LED_PIN, brightness);  // Set LED brightness

  Serial.print("Pot: ");
  Serial.print(potValue);
  Serial.print("  Brightness: ");
  Serial.println(brightness);

  delay(10);
}

