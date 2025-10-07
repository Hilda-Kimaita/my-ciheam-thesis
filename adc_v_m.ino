#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// === Pins and Constants ===
#define SENSOR_PIN PA0
const float VREF = 3.3;         // Reference voltage
const int ADC_RES = 4095;       // 12-bit ADC

// Calibrated values for soil (dry) and saturated (wet)
const int DRY_ADC = 2320;        // ADC value in soil dry
const int WET_ADC = 687 ;        // ADC value in saturated

// === LCD Initialization ===
LiquidCrystal_I2C lcd(0x27, 16, 2);  // LCD I2C address, 16x2

void setup() {
  Serial.begin(9600);
  analogReadResolution(12);         // Set ADC to 12-bit

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Soil Sensor Init");
  delay(1000);
  lcd.clear();
}

void loop() {
  int rawADC = analogRead(SENSOR_PIN);                // Read raw ADC value
  float voltage = (rawADC * VREF) / ADC_RES;          // Convert to voltage

 // Map ADC value to 0–100% moisture (WET = 100%, DRY = 0%)
 int moisture = map(rawADC, WET_ADC, DRY_ADC, 100, 0);
 moisture = constrain(moisture, 0, 100);  // Clamp to range


  // === Serial Output ===
  Serial.print("ADC: ");
  Serial.print(rawADC);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 3);
  Serial.print(" V | Moisture: ");
  Serial.print(moisture);
  Serial.println("%");

  // === LCD Output ===
  lcd.setCursor(0, 0);
  lcd.print("ADC:");
  lcd.print(rawADC);
  lcd.print("     ");  // Clear extra chars

  lcd.setCursor(0, 1);
  lcd.print("V:");
  lcd.print(voltage, 2);
  lcd.print(" M:");
  lcd.print(moisture);
  lcd.print("%   ");   // Clear extra chars

  delay(1000); // Update every second
}
