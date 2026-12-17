import json
import paho.mqtt.client as mqtt
import pymysql

# Configuration constants for MQTT and database connection
MQTT_HOST = "localhost"
MQTT_PORT = 1883
MQTT_TOPIC = "edge_device/data_logs"

DB_CONFIG = {
    "host": "localhost",
    "port": 3307,
    "user": "root",
    "password": "admin",
    "database": "edge_device"
}

# MQTT callbacks for connecting and receiving messages from the edge device. The received data is parsed and inserted into the MySQL database.
def on_connect(client, userdata, flags, rc, properties=None):
    print("Connected to MQTT:", rc)
    client.subscribe(MQTT_TOPIC)

# Callback for when a message is received from the edge device. The message is expected to be a JSON string containing the device state, which is then inserted into the MySQL database.
def on_message(client, userdata, msg):
    try:
        payload = json.loads(msg.payload.decode())

        print("Received:", payload)

        connection = pymysql.connect(**DB_CONFIG)

        with connection.cursor() as cursor:
            cursor.execute(
                """
                INSERT INTO data_logs
                (
                    device_id,
                    servo_pos,
                    light_state,
                    trigger_source
                )
                VALUES
                (
                    %s,
                    %s,
                    %s,
                    %s
                )
                """,
                (
                    payload["device_id"],
                    payload["servo_pos"],
                    payload["light_state"],
                    payload["trigger_source"]
                )
            )

        connection.commit()
        connection.close()

        print("Inserted into database")

    except Exception as e:
        print("Error:", e)

client = mqtt.Client(
    mqtt.CallbackAPIVersion.VERSION2
)

# Set MQTT callbacks and connect to the broker. The client will run indefinitely, listening for messages from the edge device and inserting them into the database as they arrive.
client.on_connect = on_connect
client.on_message = on_message

client.connect(MQTT_HOST, MQTT_PORT, 60)

client.loop_forever()