#define BUZZER 8

#define BTN1 2
#define BTN2 3
#define BTN3 4
#define BTN4 5

void setup() {
  pinMode(BUZZER, OUTPUT);
  pinMode(BTN1, INPUT_PULLUP);
  pinMode(BTN2, INPUT_PULLUP);
  pinMode(BTN3, INPUT_PULLUP);
  pinMode(BTN4, INPUT_PULLUP);
}

void loop() {
  bool b1 = digitalRead(BTN1) == LOW;
  bool b2 = digitalRead(BTN2) == LOW;
  bool b3 = digitalRead(BTN3) == LOW;
  bool b4 = digitalRead(BTN4) == LOW;

  // -------- ALL BUTTONS --------
  if (b1 && b2 && b3 && b4) {
    tone(BUZZER, 784);  // G5
  }
  // -------- THREE BUTTONS --------
  else if (b1 && b2 && b3 && !b4) {
    tone(BUZZER, 587);  // D5
  } else if (!b1 && b2 && b3 && b4) {
    tone(BUZZER, 659);  // E5
  }
  // -------- TWO BUTTONS --------
  else if (b1 && b2 && !b3 && !b4) {
    tone(BUZZER, 392);  // G4
  } else if (!b1 && b2 && b3 && !b4) {
    tone(BUZZER, 440);  // A4
  } else if (!b1 && !b2 && b3 && b4) {
    tone(BUZZER, 494);  // B4
  } else if (b1 && !b2 && !b3 && b4) {
    tone(BUZZER, 523);  // C5
  }
  // -------- SINGLE BUTTONS --------
  else if (b1 && !b2 && !b3 && !b4) {
    tone(BUZZER, 262);  // C4
  } else if (!b1 && b2 && !b3 && !b4) {
    tone(BUZZER, 294);  // D4
  } else if (!b1 && !b2 && b3 && !b4) {
    tone(BUZZER, 330);  // E4
  } else if (!b1 && !b2 && !b3 && b4) {
    tone(BUZZER, 349);  // F4
  }
  // -------- NONE --------
  else {
    noTone(BUZZER);
  }
}

