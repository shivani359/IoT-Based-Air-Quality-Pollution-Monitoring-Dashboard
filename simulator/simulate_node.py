"""Publish simulated air quality readings over MQTT: lets you test the dashboard without hardware.

Usage:
  pip install -r requirements.txt
  python simulate_node.py --topic-base yourname-airquality --nodes 4
  python simulate_node.py --topic-base yourname-airquality --spike    # periodic pollution spikes
"""
import argparse, json, random, time
import paho.mqtt.client as mqtt

p = argparse.ArgumentParser()
p.add_argument("--broker", default="broker.hivemq.com")
p.add_argument("--port", type=int, default=1883)
p.add_argument("--topic-base", default="yourname-airquality")
p.add_argument("--nodes", type=int, default=3)
p.add_argument("--interval", type=float, default=2.0)
p.add_argument("--spike", action="store_true", help="inject a pollution spike every ~60 s")
a = p.parse_args()

client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)
client.connect(a.broker, a.port, 60)
client.loop_start()

state = [{"pm25": random.uniform(15, 45), "gas": 100.0, "temp": 27.0, "hum": 48.0} for _ in range(a.nodes)]
tick = 0
while True:
    tick += 1
    for i, s in enumerate(state):
        spiking = a.spike and (tick % 30) < 8 and i == 0
        target = 160 if spiking else 30 + i * 8
        s["pm25"] = max(2, s["pm25"] + (target - s["pm25"]) * 0.3 + random.uniform(-3, 3))
        s["gas"] = max(20, min(500, s["gas"] + ((300 if spiking else 100) - s["gas"]) * 0.3 + random.uniform(-8, 8)))
        s["temp"] += random.uniform(-0.2, 0.2)
        s["hum"] = max(20, min(90, s["hum"] + random.uniform(-0.8, 0.8)))
        msg = {"node": f"node{i+1}", "temp": round(s["temp"], 1), "hum": round(s["hum"], 1),
               "gas": int(s["gas"]), "pm25": round(s["pm25"], 1), "pm10": round(s["pm25"] * 1.6, 1)}
        client.publish(f"{a.topic_base}/node{i+1}/data", json.dumps(msg))
        print(msg)
    time.sleep(a.interval)
