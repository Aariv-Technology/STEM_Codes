#include <ZMPT101B.h>

#define ACTUAL_VOLTAGE 220.0f  // Reference AC mains RMS voltage (verify with multimeter)

#define START_VALUE 0.0f
#define STOP_VALUE  1000.0f
#define STEP_VALUE  0.25f
#define TOLERANCE   1.0f

#define MAX_TOLERANCE_VOLTAGE (ACTUAL_VOLTAGE + TOLERANCE)
#define MIN_TOLERANCE_VOLTAGE (ACTUAL_VOLTAGE - TOLERANCE)

// ZMPT101B sensor output connected to GPIO 35 (matches ENERGY_MONITORING_CODE.ino)
// AC mains frequency = 50 Hz
#define VOLTAGE_PIN 35
ZMPT101B voltageSensor(VOLTAGE_PIN, 50.0);

void setup() {
  Serial.begin(115200);
  Serial.print("The Actual Voltage: ");
  Serial.println(ACTUAL_VOLTAGE);

  float sensitivityValue = START_VALUE;
  voltageSensor.setSensitivity(sensitivityValue);
  float voltageNow = voltageSensor.getRmsVoltage();

  Serial.println("Start calibration...");

  while (voltageNow > MAX_TOLERANCE_VOLTAGE || voltageNow < MIN_TOLERANCE_VOLTAGE) {
    if (sensitivityValue < STOP_VALUE) {
      sensitivityValue += STEP_VALUE;
      voltageSensor.setSensitivity(sensitivityValue);
      voltageNow = voltageSensor.getRmsVoltage();
      Serial.print(sensitivityValue);
      Serial.print(" => ");
      Serial.println(voltageNow);
    } else {
      Serial.println("Unfortunately the sensitivity value cannot be determined");
      return;
    }
  }

  Serial.print("Closest voltage within tolerance: ");
  Serial.println(voltageNow);
  Serial.print("Sensitivity Value: ");
  Serial.println(sensitivityValue, 10);
}

void loop() {}

