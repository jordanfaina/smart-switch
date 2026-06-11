#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

namespace Credentials
{
    // Wi-Fi credentials
    constexpr const char *ssid = "TomorrowLAN";
    constexpr const char *password = "fainafam";

    // Raspberry Pi IP address and MQTT port
    constexpr const char *mqttServer = "192.168.0.57";
    constexpr int mqttPort = 1883;

}