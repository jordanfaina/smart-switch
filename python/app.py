from flask import Flask, jsonify
from flask_cors import CORS
import paho.mqtt.client as mqtt
import json

# MQTT and database configuration are handled in subscriber.py
app = Flask(__name__)
CORS(app)

# Shared state (latest device state)
latest_state = {
    "light_state": False,
    "servo_pos": "DOWN",
    "trigger_source": "INIT"
}

# MQTT callbacks for connecting and receiving messages from the edge device. The received data is parsed and stored in the latest_state variable for retrieval via the /state endpoint.
def on_connect(client, userdata, flags, rc):
    print("MQTT Connected with code", rc)
    client.subscribe("edge_device/data_logs")

# Callback for when a message is received from the edge device. The message is expected to be a JSON string containing the device state, which is then stored in the latest_state variable for retrieval via the /state endpoint.
def on_message(client, userdata, msg):
    global latest_state
    try:
        payload = msg.payload.decode()
        print("MQTT Received:", payload)

        latest_state = json.loads(payload)

    except Exception as e:
        print("MQTT parse error:", e)

# Setup MQTT client
mqtt_client = mqtt.Client()
mqtt_client.on_connect = on_connect
mqtt_client.on_message = on_message

mqtt_client.connect("localhost", 1883, 60)
mqtt_client.loop_start()

# Endpoint to toggle the device state by publishing a command to the MQTT topic. The edge device is expected to listen for this command and toggle its state accordingly.
@app.route("/toggle", methods=["POST"])
def toggle():
    print("Toggle endpoint hit")

    mqtt_client.publish("edge_device/commands", "TOGGLE")

    return "OK", 200

# Endpoint to get the latest device state received from the edge device. This state is updated in real-time as messages are received via MQTT and stored in the latest_state variable.
@app.route("/state", methods=["GET"])
def state():
    return jsonify(latest_state)

# Run server
if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)