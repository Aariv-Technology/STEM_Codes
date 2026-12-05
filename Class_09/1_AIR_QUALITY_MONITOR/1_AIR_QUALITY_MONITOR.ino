#define BLYNK_TEMPLATE_ID "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Air Quality Monitor"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// ---------------- WIFI ----------------
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// ---------------- PINS ----------------
#define MQ135_PIN 34
#define DHTPIN    4
#define DHTTYPE   DHT11
#define LED_PIN   2

// ---------------- DHT ----------------
DHT dht(DHTPIN, DHTTYPE);

// ---------------- TIMER ----------------
BlynkTimer timer;

void sendSensorData() {
  // Read DHT11
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT11 sensor!");
    return;
  }

  // Read MQ135 raw value (12-bit ESP32 ADC: 0-4095)
  int airValue = analogRead(MQ135_PIN);

  String airStatus = "";

  // ---------------- AIR QUALITY STATUS ----------------
  if (airValue < 1200) {
    airStatus = "GOOD";
    digitalWrite(LED_PIN, LOW);
  } else if (airValue < 2500) {
    airStatus = "MODERATE";
    digitalWrite(LED_PIN, LOW);
  } else {
    airStatus = "POOR";
    digitalWrite(LED_PIN, HIGH);
  }

  // ---------------- SERIAL MONITOR ----------------
  Serial.println("----------------------------");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Air Quality Value: ");
  Serial.println(airValue);

  Serial.print("Air Quality Status: ");
  Serial.println(airStatus);
  Serial.println("----------------------------");

  // ---------------- SEND TO BLYNK ----------------
  Blynk.virtualWrite(V0, temperature);
  Blynk.virtualWrite(V1, humidity);
  Blynk.virtualWrite(V2, airValue);
  Blynk.virtualWrite(V3, airStatus);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.begin();

  // Connect Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Send data every 2 seconds
  timer.setInterval(2000L, sendSensorData);

  Serial.println("Air Quality Monitoring System Started");
}

void loop() {
  Blynk.run();
  timer.run();
}

