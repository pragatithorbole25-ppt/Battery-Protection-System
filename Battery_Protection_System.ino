/*
  Battery Protection System
  Arduino Uno based voltage, current and temperature monitoring
  with relay-based protection.

  Reconstructed from the project report (pages 24-29).
  Compile and calibrate with the actual sensors before connecting a battery/load.
*/

#include <LiquidCrystal.h>
#include <ACS712.h>
#include <math.h>

// Pin assignments from the report
LiquidCrystal lcd(8, 9, 10, 11, 12, 13);  // RS, E, D4, D5, D6, D7
ACS712 ACS(A1, 5.0, 1023, 185000);        // Verify sensor model/library version

const int thermistor_output = A2;
const int relayPin = 7;
const int voltagePin = A0;

// Protection limits from the report
const float MAX_TEMPERATURE_C = 40.0;
const float MAX_CURRENT_A = 1.0;
const float MIN_VOLTAGE_V = 10.0;

// Voltage divider in the report: R1 = 10k and R2 = 1k.
// This is an approximate conversion based on the report's 0-55 V mapping.
// Calibrate against a multimeter before relying on this value.
const float MAX_BATTERY_VOLTAGE = 55.0;

// The report's thermistor equation assumes a 10k fixed resistor.
// Confirm the actual divider resistor and thermistor wiring before use.
const float FIXED_RESISTOR_OHMS = 10000.0;

float temperatureC = 0.0;
float currentA = 0.0;
float batteryVoltage = 0.0;

void measureTemperature();
void measureCurrent();
void measureVoltage();
void showFault(const char *line1, float value, const char *unit);

void setup() {
  Serial.begin(9600);

  lcd.begin(16, 2);
  pinMode(relayPin, OUTPUT);

  // Report logic: relay HIGH means system permitted; LOW means trip.
  // Confirm relay module active-HIGH/active-LOW behaviour before connecting load.
  digitalWrite(relayPin, LOW);  // Start in the safer disconnected state.

  ACS.autoMidPoint();

  lcd.clear();
  lcd.print("Battery System");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1200);
}

void loop() {
  measureTemperature();
  measureCurrent();
  measureVoltage();

  Serial.println("----------------");
  Serial.print("Temperature C: ");
  Serial.println(temperatureC);
  Serial.print("Current A: ");
  Serial.println(currentA);
  Serial.print("Voltage V: ");
  Serial.println(batteryVoltage);

  // Trip immediately if any measured value crosses its report threshold.
  if (temperatureC > MAX_TEMPERATURE_C) {
    digitalWrite(relayPin, LOW);
    showFault("Over Temperature", temperatureC, "C");
  } else if (currentA > MAX_CURRENT_A) {
    digitalWrite(relayPin, LOW);
    showFault("Over Current", currentA, "A");
  } else if (batteryVoltage < MIN_VOLTAGE_V) {
    digitalWrite(relayPin, LOW);
    showFault("Low Voltage", batteryVoltage, "V");
  } else {
    digitalWrite(relayPin, HIGH);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.print(temperatureC, 1);
    lcd.print("C I:");
    lcd.print(currentA, 2);
    lcd.print("A");

    lcd.setCursor(0, 1);
    lcd.print("V:");
    lcd.print(batteryVoltage, 1);
    lcd.print("V System OK");
  }

  delay(1000);
}

void measureTemperature() {
  int adcValue = analogRead(thermistor_output);

  // Avoid division by zero and invalid logarithm values.
  if (adcValue <= 0 || adcValue >= 1023) {
    temperatureC = 999.0; // Invalid sensor reading causes a protective trip.
    return;
  }

  float outputVoltage = (adcValue * 5.0) / 1023.0;

  // Divider arrangement assumed by the equation in the report.
  float thermistorResistance =
      FIXED_RESISTOR_OHMS * ((5.0 / outputVoltage) - 1.0);

  if (thermistorResistance <= 0.0) {
    temperatureC = 999.0;
    return;
  }

  float lnR = log(thermistorResistance);

  // Steinhart-Hart constants reproduced from the report.
  float temperatureK = 1.0 /
      (0.001129148 +
       (0.000234125 * lnR) +
       (0.0000000876741 * lnR * lnR * lnR));

  temperatureC = temperatureK - 273.15;
}

void measureCurrent() {
  // ACS712 library mA_DC() returns milliamps; convert to amperes.
  // Verify/calibrate zero offset and sensitivity for the actual sensor.
  float currentMilliAmps = ACS.mA_DC();
  currentA = fabs(currentMilliAmps) / 1000.0;
}

void measureVoltage() {
  int adcValue = analogRead(voltagePin);

  // Approximate equivalent of the report's map(ADC, 0..1023, 0..55).
  batteryVoltage = (adcValue / 1023.0) * MAX_BATTERY_VOLTAGE;
}

void showFault(const char *line1, float value, const char *unit) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);

  lcd.setCursor(0, 1);
  lcd.print(value, 1);
  lcd.print(" ");
  lcd.print(unit);
  lcd.print(" RELAY OFF");
}
