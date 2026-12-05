#include <SoftwareSerial.h>

SoftwareSerial BT(2, 3);  // Arduino RX, TX

#define LED_PIN 13
#define IN1 6
#define IN2 7

String data;

void setup() {
  Serial.begin(9600);
  BT.begin(9600);
  BT.setTimeout(100);  // Avoid 1s stall if newline is omitted

  pinMode(LED_PIN, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  Serial.println("Bluetooth Home Automation Started");
}

void loop() {
  if (BT.available()) {
    data = BT.readStringUntil('\n');
    data.trim();

    Serial.print("Received Data: ");
    Serial.println(data);

    if (data == "LON") {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("LED ON");
    } else if (data == "LOFF") {
      digitalWrite(LED_PIN, LOW);
      Serial.println("LED OFF");
    } else if (data == "MON") {
      digitalWrite(IN1, HIGH);
      digitalWrite(IN2, LOW);
      Serial.println("FAN ON");
    } else if (data == "MOFF") {
      digitalWrite(IN1, LOW);
      digitalWrite(IN2, LOW);
      Serial.println("FAN OFF");
    }
  }
}

