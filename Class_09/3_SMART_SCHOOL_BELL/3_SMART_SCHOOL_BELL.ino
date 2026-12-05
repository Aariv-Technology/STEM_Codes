/*
   ESP32 SMART SCHOOL BELL SYSTEM
   --------------------------------
   FEATURES:
   - NTP REAL TIME CLOCK
   - OLED DISPLAY (SSD1306 128x64 I2C)
   - WIFI STATUS LED (GPIO 2)
   - 3 WEBPAGE SETTABLE BELL TIMINGS
   - MANUAL WEBPAGE BELL BUTTON
   - BUZZER RINGS FOR 5 SECONDS (GPIO 18)
*/

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "time.h"

// WIFI CREDENTIALS
const char* ssid     = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// NTP SETTINGS
const char* ntpServer      = "pool.ntp.org";
const long gmtOffset_sec   = 19800;  // INDIA +5:30
const int daylightOffset_sec = 0;

// OLED SETTINGS
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// WEB SERVER
WebServer server(80);

// PINS
#define BUZZER_PIN 18
#define WIFI_LED   2

// BELL TIMINGS
int bell1Hour = 9;
int bell1Minute = 0;
int bell2Hour = 12;
int bell2Minute = 30;
int bell3Hour = 16;
int bell3Minute = 0;
bool bellTriggered = false;
int lastMinute = -1;

// RING BELL
void ringBell() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.setCursor(10, 15);
  display.println("BELL");
  display.setCursor(10, 40);
  display.println("RINGING");
  display.display();

  digitalWrite(BUZZER_PIN, HIGH);
  delay(5000);
  digitalWrite(BUZZER_PIN, LOW);
}

// OLED DISPLAY
void updateDisplay() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 100)) {
    return;
  }

  display.clearDisplay();
  display.setTextColor(WHITE);

  // TITLE
  display.setTextSize(1);
  display.setCursor(10, 0);
  display.println("SMART SCHOOL BELL");
  display.drawLine(0, 10, 128, 10, WHITE);

  // TIME
  display.setTextSize(2);
  display.setCursor(5, 18);
  if (timeinfo.tm_hour < 10) display.print("0");
  display.print(timeinfo.tm_hour);
  display.print(":");
  if (timeinfo.tm_min < 10) display.print("0");
  display.print(timeinfo.tm_min);
  display.print(":");
  if (timeinfo.tm_sec < 10) display.print("0");
  display.print(timeinfo.tm_sec);

  // BELL TIMES
  display.setTextSize(1);

  // BELL 1
  display.setCursor(0, 40);
  display.print("B1: ");
  if (bell1Hour < 10) display.print("0");
  display.print(bell1Hour);
  display.print(":");
  if (bell1Minute < 10) display.print("0");
  display.print(bell1Minute);

  // BELL 2
  display.setCursor(0, 50);
  display.print("B2: ");
  if (bell2Hour < 10) display.print("0");
  display.print(bell2Hour);
  display.print(":");
  if (bell2Minute < 10) display.print("0");
  display.print(bell2Minute);

  // BELL 3
  display.setCursor(70, 40);
  display.print("B3: ");
  if (bell3Hour < 10) display.print("0");
  display.print(bell3Hour);
  display.print(":");
  if (bell3Minute < 10) display.print("0");
  display.print(bell3Minute);

  display.display();
}

// WEBPAGE
String webpage() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 School Bell</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { font-family: Arial; text-align: center; background: #f2f2f2; }
    .box {
      background: white; width: 350px; margin: 30px auto;
      padding: 20px; border-radius: 10px; box-shadow: 0 0 10px gray;
    }
    input { width: 70px; padding: 10px; margin: 5px; text-align: center; }
    button {
      padding: 12px 20px; border: none; border-radius: 5px;
      font-size: 16px; cursor: pointer;
    }
    .saveBtn { background: green; color: white; }
    .ringBtn { background: red; color: white; }
  </style>
</head>
<body>
  <div class="box">
    <h1>SMART SCHOOL BELL</h1>
    <form action="/set">
      <p>
        Bell 1:
        <input type="number" name="b1h" min="0" max="23" value="%B1H%"> :
        <input type="number" name="b1m" min="0" max="59" value="%B1M%">
      </p>
      <p>
        Bell 2:
        <input type="number" name="b2h" min="0" max="23" value="%B2H%"> :
        <input type="number" name="b2m" min="0" max="59" value="%B2M%">
      </p>
      <p>
        Bell 3:
        <input type="number" name="b3h" min="0" max="23" value="%B3H%"> :
        <input type="number" name="b3m" min="0" max="59" value="%B3M%">
      </p>
      <button class="saveBtn" type="submit">SAVE TIMINGS</button>
    </form>
    <hr>
    <h3>Manual Bell</h3>
    <button class="ringBtn" onclick="ringBell()">RING BELL</button>
  </div>
  <script>
    function ringBell() {
      fetch('/ring')
        .then(response => response.text())
        .then(() => alert("Bell Rang!"));
    }
  </script>
</body>
</html>
)rawliteral";

  page.replace("%B1H%", String(bell1Hour));
  page.replace("%B1M%", String(bell1Minute));
  page.replace("%B2H%", String(bell2Hour));
  page.replace("%B2M%", String(bell2Minute));
  page.replace("%B3H%", String(bell3Hour));
  page.replace("%B3M%", String(bell3Minute));
  return page;
}

// WEB HANDLERS
void handleRoot() {
  server.send(200, "text/html", webpage());
}

void handleSet() {
  if (server.hasArg("b1h")) bell1Hour   = constrain(server.arg("b1h").toInt(), 0, 23);
  if (server.hasArg("b1m")) bell1Minute = constrain(server.arg("b1m").toInt(), 0, 59);
  if (server.hasArg("b2h")) bell2Hour   = constrain(server.arg("b2h").toInt(), 0, 23);
  if (server.hasArg("b2m")) bell2Minute = constrain(server.arg("b2m").toInt(), 0, 59);
  if (server.hasArg("b3h")) bell3Hour   = constrain(server.arg("b3h").toInt(), 0, 23);
  if (server.hasArg("b3m")) bell3Minute = constrain(server.arg("b3m").toInt(), 0, 59);

  server.sendHeader("Location", "/");
  server.send(303);
}

void handleRing() {
  server.send(200, "text/plain", "Bell Rang");
  ringBell();
}

// SETUP
void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(WIFI_LED, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(WIFI_LED, LOW);

  // OLED START
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED Failed");
    while (1)
      ;
  }
  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.setCursor(5, 20);
  display.println("CONNECT");
  display.display();

  // WIFI CONNECT
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(WIFI_LED, HIGH);
    delay(300);
    digitalWrite(WIFI_LED, LOW);
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");
  digitalWrite(WIFI_LED, HIGH);
  Serial.println(WiFi.localIP());

  // NTP START
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  // WEB ROUTES
  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.on("/ring", handleRing);
  server.begin();

  // SHOW IP
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 10);
  display.println("CONNECTED");
  display.setCursor(0, 30);
  display.println(WiFi.localIP());
  display.display();
  delay(3000);
}

// LOOP
void loop() {
  server.handleClient();

  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 100)) {
    Serial.println("Waiting for NTP time...");
    delay(500);
    return;
  }

  int currentHour = timeinfo.tm_hour;
  int currentMinute = timeinfo.tm_min;

  // UPDATE OLED
  updateDisplay();

  // RESET EVERY MINUTE
  if (currentMinute != lastMinute) {
    bellTriggered = false;
    lastMinute = currentMinute;
  }

  // BELL 1
  if (currentHour == bell1Hour && currentMinute == bell1Minute && !bellTriggered) {
    ringBell();
    bellTriggered = true;
  }

  // BELL 2
  if (currentHour == bell2Hour && currentMinute == bell2Minute && !bellTriggered) {
    ringBell();
    bellTriggered = true;
  }

  // BELL 3
  if (currentHour == bell3Hour && currentMinute == bell3Minute && !bellTriggered) {
    ringBell();
    bellTriggered = true;
  }

  delay(200);
}

