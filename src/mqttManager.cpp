#include <WiFi.h>
#include <PubSubClient.h>
#include "Credentials.h"
#include "Controller.h"
#include "MQTTManager.h"

// Namespace to avoid name collisions
namespace
{
    WiFiClient wifiClient;
    PubSubClient mqttClient(wifiClient);
}

// Initialize the MQTT client and set up the server and callback
void MQTTManager::begin()
{
    // Set the MQTT server and callback function
    mqttClient.setServer(
        Credentials::mqttServer,
        Credentials::mqttPort);

    // Set the callback function for incoming MQTT messages
    mqttClient.setCallback(
        MQTTManager::callback);
}

// Connect to the MQTT broker with a unique client ID
void MQTTManager::connect()
{
    // Loop until we're reconnected to the MQTT broker
    while (!mqttClient.connected())
    {
        // Create a unique client ID using a random number
        String clientId =
            "ESP32-" +
            String(random(0xffff), HEX);

        // Attempt to connect to the MQTT broker
        if (mqttClient.connect(clientId.c_str()))
        {
            Serial.println(
                "MQTT Connected");

            mqttClient.subscribe(
                "edge_device/commands");
        }
        // If the connection fails, print the error state and retry after a delay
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
// Static member variable to hold the controller instance
Controller *MQTTManager::controller = nullptr;

// Set the controller instance for the MQTTManager
void MQTTManager::setController(
    Controller *c)
{
    controller = c;
}

// Callback function to handle incoming MQTT messages
void MQTTManager::callback(
    char *topic,
    byte *payload,
    unsigned int length)
{
    // Convert the payload to a String for easier handling
    String message;

    // Build the message string from the payload bytes
    for (unsigned int i = 0; i < length; i++)
    {
        message += (char)payload[i];
    }

    // Check if the topic is "edge_device/commands" and the message is "TOGGLE". If message is received, toggle the controller's state and set the source as "WIFI"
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

// Loop function to maintain the MQTT connection and process incoming messages
void MQTTManager::loop()
{
    // If the MQTT client is not connected, attempt to reconnect
    if (!mqttClient.connected())
    {
        connect();
    }
    
    mqttClient.loop();
}

// Publish a message to a specified MQTT topic
bool MQTTManager::publish(
    const char *topic,
    const char *payload)
{
    return mqttClient.publish(
        topic,
        payload);
}