const int BUTTON_PIN = 2;
const int ENA        = 9;
const int IN1        = 7;
const int IN2        = 8;

int speeds[] = {0, 100, 180, 255};
int step     = 0;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, speeds[step]);

  Serial.begin(9600);
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {    // Button pressed
    delay(50);                             // Wait for bounce to settle

    if (digitalRead(BUTTON_PIN) == LOW) {  // Confirm still pressed
      step = (step + 1) % 4;
      analogWrite(ENA, speeds[step]);
      Serial.print("Speed: ");
      Serial.println(speeds[step]);

      // Wait until button is RELEASED before continuing
      while (digitalRead(BUTTON_PIN) == LOW) {
        delay(10);
      }
      delay(50);  // Settle after release
    }
  }
}

