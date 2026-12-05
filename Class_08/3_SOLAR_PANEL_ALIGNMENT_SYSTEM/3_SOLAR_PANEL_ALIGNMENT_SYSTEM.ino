#include <Servo.h>

Servo solarServo;

const int leftLDR  = A0;  // Left LDR voltage divider (LDR to 5V, 10k to GND)
const int rightLDR = A1;  // Right LDR voltage divider (LDR to 5V, 10k to GND)

int servoPos        = 90;  // Initial Position
const int tolerance = 30;  // Ignore small differences
const int stepSize  = 1;   // Servo movement step
const int minAngle  = 0;
const int maxAngle  = 180;

void setup() {
  solarServo.attach(9);
  solarServo.write(servoPos);
  Serial.begin(9600);
}

void loop() {
  int leftValue  = analogRead(leftLDR);
  int rightValue = analogRead(rightLDR);
  int difference = leftValue - rightValue;

  Serial.print("Left: ");
  Serial.print(leftValue);
  Serial.print(" | Right: ");
  Serial.print(rightValue);
  Serial.print(" | Diff: ");
  Serial.println(difference);

  if (abs(difference) > tolerance) {
    if (difference > 0) {
      // Left LDR brighter
      servoPos -= stepSize;
      if (servoPos < minAngle) {
        servoPos = minAngle;
      }
    } else {
      // Right LDR brighter
      servoPos += stepSize;
      if (servoPos > maxAngle) {
        servoPos = maxAngle;
      }
    }
    solarServo.write(servoPos);
    delay(20);
  }

  delay(100);
}

