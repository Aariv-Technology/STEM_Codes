#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int ledPin = 13;
int sensorPin1 = 2;
long ranDelay = 0;
unsigned long startTime = 0;
float reactionTime = 0;

void setup() {
  Serial.begin(9600);

  pinMode(ledPin, OUTPUT);
  pinMode(sensorPin1, INPUT_PULLUP);
  randomSeed(analogRead(A0));

  // OLED Start
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED init failed"));
    while (1)
      ;
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
}

void loop() {
  Serial.println();
  Serial.println(F("Push the button to start game"));

  // OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println(F("Push button"));
  display.println(F("to start game"));
  display.display();

  while (digitalRead(sensorPin1) == HIGH) {
  }
  delay(200);  // Debounce start press
  while (digitalRead(sensorPin1) == LOW) {
  }

  Serial.println(F("Get Ready!"));
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.println(F("Get Ready!"));
  display.display();
  delay(1000);

  Serial.println(F("Get Set!"));
  display.clearDisplay();
  display.setCursor(10, 20);
  display.println(F("Get Set!"));
  display.display();
  delay(1000);

  ranDelay = random(1000, 5000);
  delay(ranDelay);

  Serial.println(F("Go!"));
  display.clearDisplay();
  display.setCursor(35, 20);
  display.println(F("GO!"));
  display.display();

  startTime = millis();
  digitalWrite(ledPin, HIGH);

  while (digitalRead(sensorPin1) == HIGH) {
  }

  digitalWrite(ledPin, LOW);
  reactionTime = (millis() - startTime) / 1000.0;

  Serial.println(F("Your time was"));
  Serial.print(reactionTime, 2);
  Serial.println(F(" seconds"));

  // OLED Result
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println(F("Your time was"));

  display.setTextSize(2);
  display.setCursor(0, 30);
  display.print(reactionTime, 2);
  display.println(F(" s"));
  display.display();

  delay(2000);
}

