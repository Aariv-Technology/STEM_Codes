#include <DHT.h>                // by Adafruit
#include <LiquidCrystal_I2C.h>  // by Frank de Brabander

// ── Pins ──────────────────────────────────────────────────
const int DHT_PIN = 7;    // DHT11 data pin
const int RAIN_PIN = A0;  // Rain sensor analog pin

#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C address 0x27

void setup() {
  dht.begin();
  lcd.init();
  lcd.backlight();
  Serial.begin(9600);

  // Welcome message
  lcd.setCursor(0, 0);
  lcd.print("Weather Station");
  lcd.setCursor(0, 1);
  lcd.print("Starting up...");
  delay(2000);
  lcd.clear();
}

void loop() {
  float temp = dht.readTemperature();  // Celsius
  float humidity = dht.readHumidity();
  int rainVal = analogRead(RAIN_PIN);  // 0=heavy rain, 1023=dry

  // Check if DHT reading failed
  if (isnan(temp) || isnan(humidity)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    lcd.setCursor(0, 1);
    lcd.print("Check DHT11     ");
    Serial.println("DHT11 Sensor Error!");
    delay(2000);
    return;
  }

  // ── Determine rain status ─────────────────────────────
  String rainStatus;
  if (rainVal < 300) rainStatus = "Heavy Rain      ";
  else if (rainVal < 600) rainStatus = "Light Rain      ";
  else if (rainVal < 800) rainStatus = "Drizzle         ";
  else rainStatus = "No Rain         ";

  // ── Display on LCD ────────────────────────────────────
  // Line 1: Temperature and Humidity
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp, 1);
  lcd.print("C H:");
  lcd.print(humidity, 1);
  lcd.print("%  ");

  // Line 2: Rain Status
  lcd.setCursor(0, 1);
  lcd.print(rainStatus);

  // ── Serial Monitor ────────────────────────────────────
  Serial.print("Temp: ");
  Serial.print(temp);
  Serial.print("C  ");
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print("%  ");
  Serial.print("Rain: ");
  Serial.print(rainVal);
  Serial.print("  ");
  Serial.println(rainStatus);

  delay(2000);  // Update every 2 seconds
}

