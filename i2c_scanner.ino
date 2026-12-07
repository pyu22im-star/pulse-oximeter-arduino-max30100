/*
 * I2C Bus Diagnostic Scanner for Pulse Oximeter Prototype
 * Expected Devices:
 *   - 0x57 : MAX30100 Pulse Oximeter & Heart-Rate Sensor
 *   - 0x27 : 16x2 LCD with PCF8574 I2C Backpack (or 0x3F on some variants)
 *
 * Upload this sketch first to verify both modules respond on A4 (SDA) & A5 (SCL).
 */

#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(115200);
  while (!Serial);
  Serial.println("\nI2C Bus Scanner — Pulse Oximeter Diagnostics");
}

void loop() {
  byte error, address;
  int nDevices = 0;

  Serial.println("Scanning I2C bus (0x01 to 0x7E)...");

  for (address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("  -> I2C device found at address 0x");
      if (address < 16) Serial.print("0");
      Serial.print(address, HEX);

      if (address == 0x57) {
        Serial.print("  [MAX30100 Sensor]");
      } else if (address == 0x27 || address == 0x3F) {
        Serial.print("  [16x2 I2C LCD]");
      }
      Serial.println();
      nDevices++;
    } else if (error == 4) {
      Serial.print("  -> Unknown error at address 0x");
      if (address < 16) Serial.print("0");
      Serial.println(address, HEX);
    }
  }

  if (nDevices == 0) {
    Serial.println("No I2C devices found. Check wiring and MAX30100 pull-up resistors.");
  } else {
    Serial.print("Scan complete. Total devices found: ");
    Serial.println(nDevices);
  }

  Serial.println("--------------------------------------------");
  delay(3000);
}
