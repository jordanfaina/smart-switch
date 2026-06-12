#pragma once
#include "Controller.h"

// MQTTManager class to handle all MQTT related functionality, including connecting to the broker, publishing messages, and subscribing to topics.
class MQTTManager
{
public:
    static void begin();
    static void connect();
    static void loop();

    static bool publish(
        const char *topic,
        const char *payload);

    static void setController(
        Controller *controller);

private:
    static Controller *controller;

    static void callback(
        char* topic,
        byte* payload,
        unsigned int length);
};