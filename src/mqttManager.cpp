#include "MQTTManager.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include "Credentials.h"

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

void MQTTManager::loop()
{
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