# Architecture

1. **Sense**: SDS011 (laser scattering, UART), MQ-135 (analog), DHT22 (digital).
2. **Collect**: the ESP32 reads sensors, validates SDS011 frames, builds a JSON message every 5 seconds.
3. **Transport**: MQTT publish to `<topic-base>/<node>/data`.
4. **Process**: Node-RED subscribes, computes AQI, applies the alert rule.
5. **Present and notify**: dashboard widgets, plus Telegram, email or SMS for alerts.

Scaling: each additional node uses a different `NODE_ID`; the wildcard topic `+/data` receives all of them.
