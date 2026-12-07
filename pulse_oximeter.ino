/*
 * Pulse Oximeter Using Arduino Uno and MAX30100 Sensor
 * Department of Electronics and Telecommunication Engineering (EXTC)
 * K. J. Somaiya Institute of Technology, Mumbai (2026-27)
 *
 * Hardware Connections (Shared I2C Bus):
 *   MAX30100 (Addr: 0x57)  -> VIN: 5V (or 3.3V), GND: GND, SDA: A4, SCL: A5
 *   16x2 I2C LCD (0x27)    -> VCC: 5V, GND: GND, SDA: A4, SCL: A5
 *
 * Required Libraries:
 *   1. MAX30100lib by OXullo Intersecans (MAX30100_PulseOximeter.h)
 *   2. LiquidCrystal I2C by Frank de Brabander (LiquidCrystal_I2C.h)
 *
 * Note: Ensure green-board MAX30100 modules have their 4.7k I2C pull-up
 *       resistors referenced to 3.3V/5V (not 1.8V) before powering up.
 */

#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#include <LiquidCrystal_I2C.h>

#define REPORTING_PERIOD_MS 1000

// Change 0x27 to 0x3F if your I2C LCD backpack uses address 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);
PulseOximeter pox;

uint32_t tsLastReport = 0;

void onBeatDetected() {
  Serial.println("Beat detected!");
}

void setup() {
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Pulse Oximeter");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  Serial.print("Initializing MAX30100 pulse oximeter...");
  if (!pox.begin()) {
    Serial.println(" FAILED");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("MAX30100 FAILED");
    lcd.setCursor(0, 1);
    lcd.print("Check I2C/Pullup");
    for (;;);
  } else {
    Serial.println(" SUCCESS");
  }

  // Lower IR LED current to 7.6 mA to prevent photodetector saturation
  pox.setIRLedCurrent(MAX30100_LED_CURR_7_6MA);
  pox.setOnBeatDetectedCallback(onBeatDetected);

  lcd.clear();
}

void loop() {
  // Continuously poll the MAX30100 16-sample FIFO buffer (never use delay() here)
  pox.update();

  // Refresh LCD and Serial Monitor every 1,000 ms using non-blocking timing
  if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
    float bpm = pox.getHeartRate();
    uint8_t spo2 = pox.getSpO2();

    Serial.print("Heart rate: ");
    Serial.print(bpm, 1);
    Serial.print(" bpm / SpO2: ");
    Serial.print(spo2);
    Serial.println(" %");

    lcd.setCursor(0, 0);
    lcd.print("BPM : ");
    lcd.print(bpm, 1);
    lcd.print("     ");

    lcd.setCursor(0, 1);
    lcd.print("SpO2: ");
    lcd.print(spo2);
    lcd.print("%     ");

    tsLastReport = millis();
  }
}
