#include <WiFi.h>
#include <PubSubClient.h>
#include "Credentials.h"
#include "Controller.h"
#include "MQTTManager.h"

namespace
{
    WiFiClient wifiClient;
    PubSubClient mqttClient(wifiClient);
}

void MQTTManager::begin()
{
    mqttClient.setServer(
        Credentials::mqttServer,
        Credentials::mqttPort);

    mqttClient.setCallback(
        MQTTManager::callback);
}

void MQTTManager::connect()
{
    while (!mqttClient.connected())
    {
        String clientId =
            "ESP32-" +
            String(random(0xffff), HEX);

        if (mqttClient.connect(clientId.c_str()))
        {
            Serial.println(
                "MQTT Connected");

            mqttClient.subscribe(
                "edge_device/commands");
        }
        else
        {
            Serial.print(
                "MQTT Failed: ");

            Serial.println(
                mqttClient.state());

            delay(5000);
        }
    }
}

Controller *MQTTManager::controller = nullptr;

void MQTTManager::setController(
    Controller *c)
{
    controller = c;
}

void MQTTManager::callback(
    char *topic,
    byte *payload,
    unsigned int length)
{
    String message;

    for (unsigned int i = 0; i < length; i++)
    {
        message += (char)payload[i];
    }

    if (String(topic) == "edge_device/commands")
    {
        if (message == "TOGGLE")
        {
            if (controller != nullptr)
            {
                controller->toggle("WIFI");
            }
        }
    }
}

void MQTTManager::loop()
{
    if (!mqttClient.connected())
    {
        connect();
    }

    mqttClient.loop();
}

bool MQTTManager::publish(
    const char *topic,
    const char *payload)
{
    return mqttClient.publish(
        topic,
        payload);
}