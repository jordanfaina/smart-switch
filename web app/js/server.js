const express = require("express");
const mqtt = require("mqtt");

const app = express();

const mqttClient = mqtt.connect("mqtt://localhost");

mqttClient.on("connect", () => {
    console.log("MQTT Connected");
});

app.post("/toggle", (req, res) => {

    mqttClient.publish(
        "edge_device/commands",
        "TOGGLE"
    );

    res.sendStatus(200);
});

app.listen(3000);