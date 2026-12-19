# Wiring

| Sensor pin | ESP32 pin | Notes |
|---|---|---|
| DHT22 DATA | GPIO 4 | 10 kΩ pull-up to 3.3 V, VCC 3.3 V |
| MQ-135 AO | GPIO 34 | **Through a voltage divider** (see below), VCC 5 V |
| SDS011 TX | GPIO 16 (RX2) | 3.3 V logic, fine for the ESP32 |
| SDS011 RX | GPIO 17 (TX2) | |
| SDS011 5V / GND | 5 V / GND | Needs a stable 5 V supply |

## Important: MQ-135 voltage divider

The MQ-135 module runs at 5 V, so its analog output can reach about 5 V. ESP32 ADC pins tolerate 3.3 V at most. Use two resistors, for example 10 kΩ (top, from AO) and 20 kΩ (bottom, to GND), and connect GPIO 34 to the midpoint. This scales 5 V down to about 3.3 V.

The MQ-135 output voltage generally rises as gas concentration rises.

## Optional
- Red/green LED or buzzer on spare GPIOs for local air quality indication (use a 220 Ω resistor per LED).
