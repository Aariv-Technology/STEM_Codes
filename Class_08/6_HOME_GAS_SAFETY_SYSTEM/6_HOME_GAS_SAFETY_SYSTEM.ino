#include <Servo.h>

// Pin Definitions
const int mq2Pin    = A0;
const int relayPin  = 7;  // Active-LOW relay module
const int buzzerPin = 8;
const int greenLed  = 4;
const int redLed    = 5;
const int servoPin  = 6;
const int buttonPin = 2;

// Servo Object
Servo windowServo;

// Variables
int gasValue = 0;
bool relayState = false;  // false = Relay OFF (HIGH), true = Relay ON (LOW)
bool lastButtonState = HIGH;

// Gas Threshold
int gasThreshold = 350;

void setup() {
  Serial.begin(9600);

  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);

  // Initial State (Relay OFF)
  digitalWrite(relayPin, HIGH);
  digitalWrite(buzzerPin, LOW);
  digitalWrite(greenLed, HIGH);
  digitalWrite(redLed, LOW);

  windowServo.attach(servoPin);
  windowServo.write(0);  // Window closed

  Serial.println("HOME GAS SAFETY SYSTEM");
}

void loop() {
  // Read MQ2 Sensor
  gasValue = analogRead(mq2Pin);

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  // =========================
  // GAS DETECTED
  // =========================
  if (gasValue > gasThreshold) {
    Serial.println("GAS LEAK DETECTED!");

    // Open Window
    windowServo.write(90);

    // Force Relay OFF (safety cutoff)
    relayState = false;
    digitalWrite(relayPin, HIGH);

    // Buzzer ON
    digitalWrite(buzzerPin, HIGH);

    // LEDs
    digitalWrite(redLed, HIGH);
    digitalWrite(greenLed, LOW);
  }
  // =========================
  // NORMAL CONDITION
  // =========================
  else {
    Serial.println("SAFE");

    // Close Window
    windowServo.write(0);

    // Buzzer OFF
    digitalWrite(buzzerPin, LOW);

    // LEDs
    digitalWrite(redLed, LOW);
    digitalWrite(greenLed, HIGH);

    // Push Button Toggle (active-LOW relay)
    bool buttonState = digitalRead(buttonPin);

    if (buttonState == LOW && lastButtonState == HIGH) {
      relayState = !relayState;
      digitalWrite(relayPin, relayState ? LOW : HIGH);
      delay(300);
    }

    lastButtonState = buttonState;
  }

  delay(200);
}

