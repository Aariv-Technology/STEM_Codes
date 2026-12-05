#include <Servo.h>

#define IR1 2
#define IR2 3

#define RED_LED 4
#define GREEN_LED 5

#define SERVO_PIN 9

Servo gateServo;

int ir1State;
int ir2State;
bool gateClosed = false;  // Tracks gate state to prevent repeated/oscillating cycles

void setup() {
  Serial.begin(9600);

  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  gateServo.attach(SERVO_PIN);

  // Gate OPEN initially
  gateServo.write(90);
  gateClosed = false;

  // Green ON means gate open
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  Serial.println("Automatic Railway Gate System Started");
}

void loop() {
  ir1State = digitalRead(IR1);
  ir2State = digitalRead(IR2);

  Serial.print("IR1: ");
  Serial.print(ir1State);
  Serial.print("  IR2: ");
  Serial.println(ir2State);

  // Train detected at Sensor 1 (close gate if currently open)
  if (ir1State == LOW && !gateClosed) {
    Serial.println("Train Arriving - Gate Closing");

    gateServo.write(0);  // Close gate
    gateClosed = true;

    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);

    delay(1000);
  }

  // Train passed Sensor 2 (open gate if currently closed)
  if (ir2State == LOW && gateClosed) {
    Serial.println("Train Passed - Gate Opening");

    gateServo.write(90);  // Open gate
    gateClosed = false;

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);

    delay(1000);
  }

  delay(100);
}

