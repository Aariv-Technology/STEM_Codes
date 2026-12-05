#define BLYNK_TEMPLATE_ID "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Energy Monitoring System"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ZMPT101B.h>
#include <ACS712.h>

char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";

//---------------- Voltage (ZMPT101B) -----------------
#define VOLTAGE_PIN 35
#define SENSITIVITY 500.0f  // Update using value from VOLTAGE_CALIBRATION.ino

ZMPT101B voltageSensor(VOLTAGE_PIN, 50.0);

//---------------- Current (ACS712) -----------------
#define CURRENT_PIN 34

// ACS712 30A = 66 mV/A (use voltage divider if sensor output exceeds 3.3V)
ACS712 ACS(CURRENT_PIN, 3.3, 4095, 66);

//---------------------------------------------------
BlynkTimer timer;

float voltage = 0;
float current = 0;
float power = 0;
float energy = 0;

const float POWER_FACTOR = 0.8;  // Adjust for your load type

unsigned long previousMillis = 0;

void sendData() {
  voltage = voltageSensor.getRmsVoltage();

  float totalCurrent = 0;
  for (int i = 0; i < 20; i++) {
    totalCurrent += ACS.mA_AC_sampling();
  }
  current = (totalCurrent / 20.0) / 1000.0;

  power = voltage * current * POWER_FACTOR;

  unsigned long now = millis();
  float hours = (now - previousMillis) / 3600000.0;
  energy += power * hours / 1000.0;
  previousMillis = now;

  Serial.println("--------------------------");
  Serial.print("Voltage : ");
  Serial.print(voltage, 1);
  Serial.println(" V");

  Serial.print("Current : ");
  Serial.print(current, 3);
  Serial.println(" A");

  Serial.print("Power   : ");
  Serial.print(power, 2);
  Serial.println(" W");

  Serial.print("Energy  : ");
  Serial.print(energy, 4);
  Serial.println(" kWh");

  Blynk.virtualWrite(V0, voltage);
  Blynk.virtualWrite(V1, current);
  Blynk.virtualWrite(V2, power);
  Blynk.virtualWrite(V3, energy);
}

void setup() {
  Serial.begin(115200);

  voltageSensor.setSensitivity(SENSITIVITY);
  delay(1000);

  Serial.println("Calibrating ACS712 (keep load OFF)...");
  ACS.autoMidPoint();

  Serial.print("MidPoint : ");
  Serial.println(ACS.getMidPoint());

  Serial.print("Noise : ");
  Serial.println(ACS.getNoisemV());

  previousMillis = millis();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(1000L, sendData);
}

void loop() {
  Blynk.run();
  timer.run();
}

