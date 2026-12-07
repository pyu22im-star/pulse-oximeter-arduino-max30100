# Pulse Oximeter Using Arduino Uno and MAX30100 Sensor

A compact, low-cost, non-invasive embedded pulse oximeter built with an **Arduino Uno (ATmega328P)**, a **MAX30100** integrated optical sensor, and a **16x2 I2C LCD** display. Developed as a B.Tech Mini Project in the **Department of Electronics and Telecommunication Engineering (EXTC), K. J. Somaiya Institute of Technology, Mumbai (2026-27)**.

---

## Overview & Features

- **Real-Time Vital Monitoring:** Measures heart rate (**BPM**) and peripheral capillary oxygen saturation (**SpO2 %**) non-invasively from a fingertip using dual-wavelength photoplethysmography (660 nm Red & 880 nm IR).
- **Minimal-Wiring Shared I2C Bus:** Both the MAX30100 sensor (`0x57`) and the 16x2 LCD backpack (`0x27`) share the Arduino Uno's hardware I2C pins (`A4` SDA, `A5` SCL).
- **Non-Blocking Firmware:** Continuously polls the MAX30100 16-sample FIFO via `pox.update()` and updates the LCD/Serial Monitor every 1,000 ms using `millis()` to prevent buffer overflows.
- **Low Cost:** Complete hardware bill of materials under ₹750.

---

## System Architecture

### Block Diagram
![Block Diagram](schematics/block_diagram.png)

### Circuit Diagram
![Circuit Diagram](schematics/circuit_diagram.png)

---

## Pinout & Wiring Table

| Sr. No. | Component 1 | Component 2 | Peripheral Pin | Arduino Uno Pin |
| :---: | :--- | :--- | :--- | :--- |
| 1 | MAX30100 Sensor | Arduino Uno | `VIN` | `5V` (or `3.3V` per module) |
| 2 | MAX30100 Sensor | Arduino Uno | `GND` | `GND` |
| 3 | MAX30100 Sensor | Arduino Uno | `SDA` | `A4 (SDA)` |
| 4 | MAX30100 Sensor | Arduino Uno | `SCL` | `A5 (SCL)` |
| 5 | 16x2 I2C LCD | Arduino Uno | `VCC` | `5V` |
| 6 | 16x2 I2C LCD | Arduino Uno | `GND` | `GND` |
| 7 | 16x2 I2C LCD | Arduino Uno | `SDA` | `A4 (SDA)` |
| 8 | 16x2 I2C LCD | Arduino Uno | `SCL` | `A5 (SCL)` |

---

## Hardware Troubleshooting (Green MAX30100 Pull-Up Fix)

If your 16x2 LCD works (`0x27`) but the MAX30100 shows **`MAX30100 FAILED`** or is missed by `i2c_scanner.ino`:

1. **Root Cause:** Many green-board MAX30100 breakout modules tie their onboard 4.7 kΩ I2C pull-up resistors (`SDA`, `SCL`, `INT`) to the internal **1.8V** rail, which falls below the Arduino Uno's 5V logic HIGH threshold ($V_{IH}$).
2. **PCB Modification:** Carefully cut the trace isolating the onboard pull-up resistor bank from the 1.8V rail and solder a jumper/bridge to re-reference the pull-ups to the **3.3V** supply pad (or remove the onboard pull-ups and attach external 4.7 kΩ resistors to 3.3V/5V).
3. **Verification:** Re-run `i2c_scanner.ino` at `115200` baud—both `0x57` (MAX30100) and `0x27` (LCD) should appear immediately.

---

## Software Setup & How to Run

1. Open **Arduino IDE** and install these two libraries via **Library Manager**:
   - `MAX30100lib` by **OXullo Intersecans**
   - `LiquidCrystal I2C` by **Frank de Brabander**
2. Upload `i2c_scanner.ino`, open **Serial Monitor** at `115200` baud, and verify addresses `0x57` and `0x27` (update `LiquidCrystal_I2C lcd(0x27, 16, 2);` to `0x3F` if your LCD reports `0x3F`).
3. Upload `pulse_oximeter.ino`.
4. Rest your index fingertip lightly and steadily over the MAX30100 sensor window for 5–10 seconds until BPM and SpO2 (%) stabilize on the LCD.

---

## Repository Structure

```text
pulse-oximeter-arduino-max30100/
├── pulse_oximeter.ino              # Main Arduino C++ firmware
├── i2c_scanner.ino                 # I2C bus diagnostic utility (0x57 & 0x27)
├── schematics/
│   ├── block_diagram.png           # System block diagram with subblocks
│   ├── circuit_diagram.png         # Pin-to-pin wiring schematic
│   ├── pcb_layout.png              # Single-sided FR-4 carrier PCB layout
│   └── flowchart.png               # Software execution flowchart
├── README.md                       # Documentation, wiring, and troubleshooting
├── .gitignore
└── LICENSE
```

---

## Bill of Materials

| Sr. No. | Component | Quantity | Est. Cost (INR) |
| :---: | :--- | :---: | :---: |
| 1 | Arduino Uno (ATmega328P) | 1 | ₹350 |
| 2 | MAX30100 Pulse Oximeter Sensor Module | 1 | ₹110 |
| 3 | 16x2 LCD with PCF8574 I2C Backpack | 1 | ₹95 |
| 4 | Breadboard / Zero-PCB & Jumper Wires | 1 Set | ₹130 |
| 5 | USB Type-B Cable / 9V DC Adapter | 1 | ₹30 |
| | **Total** | | **₹715** |

---

## References

1. N. Agrawal, S. Agrawal, A. Kumar, and M. R. Kini, "Optimized Low Power Low Cost Pulse Oximeter for Remote Patient Monitoring," *2013 Texas Instruments India Educators' Conference (TIIEC)*, Bangalore, India, 2013, pp. 69-76, doi: 10.1109/TIIEC.2013.20.
2. J. G. Webster, *Design of Pulse Oximeters*, Bristol, UK: Institute of Physics Publishing, 1997.
3. A. Jubran, "Pulse oximetry," *Critical Care*, vol. 19, no. 1, p. 272, Jul. 2015.
4. Maxim Integrated (Analog Devices), "MAX30100: Pulse Oximeter and Heart-Rate Sensor IC for Wearable Health," *Datasheet, Rev. 0*, Sep. 2014.
5. Arduino, "Arduino Uno Rev3 Technical Specifications & ATmega328P Documentation," 2024.
6. M. Ionescu, "Measuring Blood Oxygen and Heart Rate with the MAX 30100 Pulse Oximeter Sensor," *Fiabilitate si Durabilitate - Fiability & Durability*, no. 1, pp. 235-240, 2023.
