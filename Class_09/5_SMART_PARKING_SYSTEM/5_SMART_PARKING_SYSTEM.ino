/************************************************
   ESP32 SMART PARKING BOOKING SYSTEM
   -----------------------------------
   FEATURES:
   - ESP32 Hotspot (AP Mode)
   - Live Parking Webpage
   - Car must arrive at gate first
   - Booking allowed only if slot available
   - Gate opens only after booking
   - 2 Parking Slot IR Sensors
   - 1 Gate Servo
************************************************/

#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

/************ HOTSPOT ************/
const char* apSSID     = "SmartParking";
const char* apPassword = "YOUR_HOTSPOT_PASSWORD";  // Min 8 chars for ESP32 AP

/************ PINS ************/
// IR Sensors (LOW = obstacle/car detected)
#define GATE_IR    5
#define SLOT1_IR   18
#define SLOT2_IR   19

// Servo
#define GATE_SERVO 4

/************ OBJECTS ************/
Servo gateServo;
WebServer server(80);

/************ VARIABLES ************/
bool carAtGate = false;
bool slot1Occupied = false;
bool slot2Occupied = false;

/************************************************
                HTML PAGE
************************************************/
String webpage() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>Smart Parking</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta http-equiv="refresh" content="2">
  <style>
    body { font-family: Arial; text-align: center; background: #f2f2f2; }
    .card {
      background: white; padding: 20px; margin: 20px auto;
      width: 320px; border-radius: 15px; box-shadow: 0 0 10px gray;
    }
    button {
      padding: 12px 25px; font-size: 18px; border: none;
      border-radius: 10px; background: #4CAF50; color: white; cursor: pointer;
    }
    button:disabled { background: gray; }
    .status { font-size: 24px; font-weight: bold; margin: 10px; }
    .available { color: green; }
    .occupied { color: red; }
    .wait { color: orange; }
  </style>
</head>
<body>
  <h1>SMART PARKING SYSTEM</h1>

  <div class="card">
    <h2>Gate Status</h2>
)rawliteral";

  if (carAtGate) {
    page += "<div class='status wait'>CAR DETECTED</div>";
  } else {
    page += "<div class='status available'>WAITING FOR CAR</div>";
  }

  page += R"rawliteral(
  </div>

  <div class="card">
    <h2>Parking Slot 1</h2>
)rawliteral";

  if (slot1Occupied) {
    page += "<div class='status occupied'>OCCUPIED</div>";
  } else {
    page += "<div class='status available'>AVAILABLE</div>";
  }

  if (!slot1Occupied && carAtGate) {
    page += "<a href='/book1'><button>BOOK SLOT 1</button></a>";
  }

  page += R"rawliteral(
  </div>

  <div class="card">
    <h2>Parking Slot 2</h2>
)rawliteral";

  if (slot2Occupied) {
    page += "<div class='status occupied'>OCCUPIED</div>";
  } else {
    page += "<div class='status available'>AVAILABLE</div>";
  }

  if (!slot2Occupied && carAtGate) {
    page += "<a href='/book2'><button>BOOK SLOT 2</button></a>";
  }

  page += R"rawliteral(
  </div>
</body>
</html>
)rawliteral";

  return page;
}

/************************************************
                WEB HANDLERS
************************************************/
void handleRoot() {
  server.send(200, "text/html", webpage());
}

void openGateForEntry() {
  gateServo.write(90);
  delay(5000);
  gateServo.write(0);
}

/******** BOOK SLOT 1 ********/
void handleBook1() {
  bool booked = (!slot1Occupied && carAtGate);
  server.sendHeader("Location", "/");
  server.send(303);

  if (booked) {
    Serial.println("Slot 1 Booked");
    openGateForEntry();
    carAtGate = false;
  }
}

/******** BOOK SLOT 2 ********/
void handleBook2() {
  bool booked = (!slot2Occupied && carAtGate);
  server.sendHeader("Location", "/");
  server.send(303);

  if (booked) {
    Serial.println("Slot 2 Booked");
    openGateForEntry();
    carAtGate = false;
  }
}

/************************************************
                    SETUP
************************************************/
void setup() {
  Serial.begin(115200);

  /******** IR PINS ********/
  pinMode(GATE_IR, INPUT);
  pinMode(SLOT1_IR, INPUT);
  pinMode(SLOT2_IR, INPUT);

  /******** SERVO ********/
  gateServo.attach(GATE_SERVO);
  gateServo.write(0);

  /******** HOTSPOT ********/
  WiFi.softAP(apSSID, apPassword);
  Serial.println("\nESP32 Hotspot Started");
  Serial.print("SSID: ");
  Serial.println(apSSID);
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  /******** WEB SERVER ********/
  server.on("/", handleRoot);
  server.on("/book1", handleBook1);
  server.on("/book2", handleBook2);
  server.begin();

  Serial.println("Web Server Started");
}

/************************************************
                    LOOP
************************************************/
void loop() {
  server.handleClient();

  /******** SLOT STATUS ********/
  slot1Occupied = (digitalRead(SLOT1_IR) == LOW);
  slot2Occupied = (digitalRead(SLOT2_IR) == LOW);

  /******** GATE DETECTION ********/
  carAtGate = (digitalRead(GATE_IR) == LOW);

  /******** SERIAL STATUS ********/
  Serial.print("Gate: ");
  Serial.print(carAtGate ? "Car Waiting" : "No Car");

  Serial.print(" | Slot1: ");
  Serial.print(slot1Occupied ? "Occupied" : "Available");

  Serial.print(" | Slot2: ");
  Serial.println(slot2Occupied ? "Occupied" : "Available");

  delay(200);
}

