/*************************************************
       ESP32 WATER LEVEL MONITORING
       HC-SR04 + BLYNK IoT
**************************************************/

#define BLYNK_TEMPLATE_ID "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Water Level Monitor"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// WiFi Credentials
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

// Ultrasonic Sensor Pins
#define TRIG_PIN 5
#define ECHO_PIN 18

// Tank Height in CM
#define TANK_HEIGHT 100.0

// Sensor Samples
#define SAMPLES 5

BlynkTimer timer;

bool fullSent = false;
bool emptySent = false;

//-----------------------------------------
// GET DISTANCE USING MEDIAN FILTER
//-----------------------------------------
float getDistance() {
  float readings[SAMPLES];
  int count = 0;

  for (int i = 0; i < SAMPLES; i++) {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH, 30000);

    if (duration > 0) {
      float distance = duration * 0.0343 / 2.0;

      if (distance >= 2 && distance <= TANK_HEIGHT + 20) {
        readings[count] = distance;
        count++;
      }
    }

    delay(50);
  }

  if (count == 0) {
    return -1;
  }

  // Sort readings
  for (int i = 0; i < count - 1; i++) {
    for (int j = i + 1; j < count; j++) {
      if (readings[i] > readings[j]) {
        float temp = readings[i];
        readings[i] = readings[j];
        readings[j] = temp;
      }
    }
  }

  // Calculate Median
  if (count % 2 == 0) {
    return (readings[count / 2 - 1] + readings[count / 2]) / 2.0;
  }

  return readings[count / 2];
}

//-----------------------------------------
// SEND WATER LEVEL TO BLYNK
//-----------------------------------------
void sendWaterLevel() {
  float distance = getDistance();

  if (distance < 0) {
    Serial.println("Sensor Error!");
    return;
  }

  float level = ((TANK_HEIGHT - distance) / TANK_HEIGHT) * 100.0;
  level = constrain(level, 0, 100);

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | Water Level: ");
  Serial.print(level);
  Serial.println("%");

  // Send data to Blynk
  Blynk.virtualWrite(V0, level);
  Blynk.virtualWrite(V1, distance);

  //-------------------------------------
  // FULL TANK NOTIFICATION
  //-------------------------------------
  if (level >= 95) {
    if (!fullSent) {
      Blynk.logEvent(
        "tank_full",
        "Water Tank is FULL. Switch OFF the motor."
      );
      fullSent = true;
      emptySent = false;
    }
  }
  //-------------------------------------
  // EMPTY TANK NOTIFICATION
  //-------------------------------------
  else if (level <= 10) {
    if (!emptySent) {
      Blynk.logEvent(
        "tank_empty",
        "Water Tank is EMPTY. Switch ON the motor."
      );
      emptySent = true;
      fullSent = false;
    }
  }
  //-------------------------------------
  // RESET NOTIFICATION FLAGS
  //-------------------------------------
  else {
    fullSent = false;
    emptySent = false;
  }
}

//-----------------------------------------
// SETUP
//-----------------------------------------
void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Update every 5 seconds
  timer.setInterval(5000L, sendWaterLevel);

  Serial.println("Water Level Monitoring Started!");
}

//-----------------------------------------
// MAIN LOOP
//-----------------------------------------
void loop() {
  Blynk.run();
  timer.run();
}

