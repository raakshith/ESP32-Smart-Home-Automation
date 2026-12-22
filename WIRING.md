# Wiring and Safety Notes

| Module | Module pin | ESP32 connection |
|---|---|---|
| PIR | VCC | VIN/5V only if supported by your PIR module |
| PIR | OUT | GPIO 27 |
| PIR | GND | GND |
| IR module | VCC | 3.3V (if supported by the module) |
| IR module | AO | GPIO 34 |
| IR module | GND | GND |
| Relay | IN | GPIO 26 |
| Relay | VCC | Supply required by the relay module |
| Relay | GND | Common GND |
| LED | Anode | GPIO 18 through 220 Ω resistor |
| LED | Cathode | GND |
| Buzzer | + | GPIO 25 (use a driver if required) |
| Buzzer | - | GND |

## Important
- GPIO 34 is input-only and is suitable for analog input.
- GPIO 34 is on ADC1, avoiding the ESP32 ADC2/Wi-Fi conflict.
- Never apply more than 3.3 V to an ESP32 GPIO.
- Verify the output voltage of the PIR OUT and IR AO pins before connecting.
- Use a common ground between the ESP32 and sensor/output modules.
- Do not wire mains voltage on a breadboard.
- Relay active level differs by module. If the relay is reversed, swap `RELAY_ON` and `RELAY_OFF` in the sketch.
