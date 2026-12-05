#define BLYNK_TEMPLATE_ID "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Touch with Cloud Automation"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

#define TOUCH_PIN 5
#define RELAY_PIN 23
#define WIFI_LED  2

bool relayState = HIGH;  // Active-LOW relay OFF at startup

void toggleRelay() {
  relayState = !relayState;
  digitalWrite(RELAY_PIN, relayState);

  // Sync button pulse animation on V0 (Push mode)
  Blynk.virtualWrite(V0, 1);
  delay(100);
  Blynk.virtualWrite(V0, 0);

  Serial.println(relayState == LOW ? "Relay ON" : "Relay OFF");
}

// Cloud Push Button
BLYNK_WRITE(V0) {
  if (param.asInt() == 1) {
    toggleRelay();
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(TOUCH_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(WIFI_LED, OUTPUT);

  digitalWrite(RELAY_PIN, relayState);

  // WiFi connect
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(WIFI_LED, HIGH);
    delay(300);
    digitalWrite(WIFI_LED, LOW);
    delay(300);
    Serial.print(".");
  }

  digitalWrite(WIFI_LED, HIGH);
  Serial.println("\nWiFi Connected");

  // Blynk connect
  Blynk.config(BLYNK_AUTH_TOKEN);
  Blynk.connect();

  Serial.println("Blynk Connected");
}

void loop() {
  Blynk.run();

  int touchData = digitalRead(TOUCH_PIN);

  // Touch toggle
  if (touchData == HIGH) {
    toggleRelay();
    delay(300);

    // Wait for touch release without triggering ESP32 Watchdog
    while (digitalRead(TOUCH_PIN) == HIGH) {
      Blynk.run();
      delay(10);
    }
  }
}

