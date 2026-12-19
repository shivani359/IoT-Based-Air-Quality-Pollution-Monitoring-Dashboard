# IoT Air Quality and Pollution Monitoring Dashboard

An ESP32-based system that measures PM2.5, PM10, a gas index, temperature and humidity, sends the readings over MQTT, shows them on a live dashboard, and raises an alert when pollution crosses a safe limit.

**Live demo (simulated data):** open `dashboard-demo/index.html` in a browser, then press "Simulate pollution spike".

![Dashboard screenshot](docs/screenshot.png)
<!-- Replace with a real screenshot or GIF of the dashboard -->

## Architecture

```
SDS011 (PM2.5/PM10) ─┐
MQ-135 (gas index)  ─┼─> ESP32 ──Wi-Fi/MQTT──> Broker ──> Node-RED / Grafana ──> Dashboard + Alerts
DHT22 (temp/humidity)┘
```

| Layer | Choice |
|---|---|
| Microcontroller | ESP32 DevKit |
| Sensors | SDS011, MQ-135, DHT22 |
| Transport | MQTT (Mosquitto or HiveMQ for testing) |
| Processing | Node-RED (AQI calculation and alert rule) |
| Visualisation | Node-RED Dashboard or Grafana + InfluxDB |

## Repository layout

```
firmware/air_node/    ESP32 Arduino sketch (checksum-verified SDS011 parsing, JSON over MQTT)
simulator/            Python script that publishes fake readings, so no hardware is needed
node-red/flow.json    Import into Node-RED: MQTT in -> AQI -> alert
dashboard-demo/       Standalone browser demo of the dashboard
docs/                 Wiring, AQI method, architecture notes
```

## Quick start (no hardware)

1. `cd simulator && pip install -r requirements.txt`
2. `python simulate_node.py --topic-base yourname-airquality --nodes 3 --spike`
3. In Node-RED, import `node-red/flow.json` and change the topic to `yourname-airquality/+/data`. Deploy and watch the debug sidebar.

## Quick start (hardware)

1. Wire the sensors as in `docs/wiring.md`. The MQ-135 output needs a voltage divider.
2. Copy `firmware/air_node/secrets.h.example` to `secrets.h` and fill in your Wi-Fi and a unique topic.
3. Install the `PubSubClient` and `DHT sensor library` packages, then flash `air_node.ino`.

## MQTT message

Topic: `<topic-base>/<node>/data`

```json
{"node":"node1","temp":27.4,"hum":48.2,"gas":112,"pm25":31.5,"pm10":50.4}
```

## Alert rule

An alert fires when PM2.5 is above 100 µg/m³ or the gas index is above 250. Delivery (Telegram, email, SMS) is added after the alert output in Node-RED.

## Limitations (honest notes)

- The MQ-135 gives a relative index, not a calibrated ppm value. It needs a 24 to 48 hour burn-in and calibration against a reference.
- AQI is computed from PM2.5 only, using the US EPA breakpoints. India's NAQI uses different breakpoints and more pollutants.
- A public MQTT broker is for testing only. Use a private broker with authentication for any real deployment.

## Roadmap

- [ ] Grafana + InfluxDB long-term storage
- [ ] Telegram alert node
- [ ] Multi-node map panel
- [ ] Solar plus Li-ion power
- [ ] Trend forecasting (TinyML)

## What I learned / resume bullets

- Built an end-to-end IoT pipeline from sensor to dashboard to alert using ESP32 and MQTT.
- Fixed a UART parsing issue by adding header sync and checksum validation for the SDS011 frames.
- Designed a hardware-free simulator so the full stack can be tested and demoed.

## License

MIT
