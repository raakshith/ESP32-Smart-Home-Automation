# ESP32 Smart Home Automation and Security System

An IoT-based prototype using an ESP32, PIR motion sensor and analog IR obstacle sensor. It provides automatic output control and a phone-friendly dashboard hosted by the ESP32 Wi-Fi access point.

## Features
- PIR motion detection
- Analog IR obstacle detection
- Automatic mode: sensor alert activates relay, LED and buzzer
- Manual mode: phone dashboard controls each output
- Live sensor and output status
- ESP32-hosted Wi-Fi dashboard (no router or internet required)

## Hardware
- ESP32 Dev Module
- PIR motion sensor (e.g. HC-SR501)
- IR obstacle sensor with analog output (AO)
- Relay module
- LED and 220 ohm resistor
- Buzzer
- Breadboard and jumper wires

## Pin connections

| Component | ESP32 |
|---|---:|
| PIR OUT | GPIO 27 |
| IR AO | GPIO 34 |
| Relay IN | GPIO 26 |
| LED (through 220 Ω resistor) | GPIO 18 |
| Buzzer + | GPIO 25 |
| GND | Common GND |

Power each module according to its specifications. GPIO inputs must never exceed 3.3 V. Check the voltage on PIR OUT and IR AO; use a suitable level shifter or divider if needed. Use a transistor driver if the buzzer requires more current than an ESP32 GPIO can safely supply.

**Safety:** Do not connect household AC mains to a breadboard. Demonstrate the relay with a suitable low-voltage load.

## Upload and use
1. Open `src/SmartHome.ino` in Arduino IDE.
2. Install the ESP32 board support package.
3. Select **ESP32 Dev Module** and the correct serial port.
4. Upload the sketch.
5. Connect a phone to Wi-Fi `SmartHome_ESP32`.
6. Password: `12345678`.
7. Open `http://192.168.4.1` in the phone browser.

Change the example Wi-Fi password in the sketch before sharing or deploying the project publicly.

## IR calibration
The sketch currently uses `IR_THRESHOLD` = `2300` and the LOW-detection comparison because the observed dashboard behavior was reported as inverted. Sensor readings can vary with module, supply voltage, distance and lighting. Watch **IR Analog Value** on the dashboard with no object and with an object at the intended detection distance.

- If the value is **lower** when an object is detected, keep `IR_DETECT_POLARITY LOW`.
- If the value is **higher** when an object is detected, change it to `HIGH`.
- Set `IR_THRESHOLD` between the measured no-object and object values.

Earlier bench readings supplied during development were approximately 3567 at 5 cm and 1160 at 10 cm. Recheck after moving AO to GPIO 34; do not assume the threshold is universal.

## Repository structure
- `src/SmartHome.ino` — Arduino sketch
- `docs/WIRING.md` — wiring and safety notes
- `images/` — add your own prototype and dashboard photos here

## Team
- Raakshith T
- Ragav Kumar S
- Sarathi L
- Elakkiya S
- Padmaraj

## License
This project is provided for educational and demonstration purposes. See `LICENSE`.
