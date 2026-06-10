#include "WifiManager.h"
#include <WiFi.h>
#include <Arduino.h>
#include "Credentials.h"

void WifiManager::connect()
{
    if (WiFi.status() == WL_CONNECTED)
    {
        return;
    }

    WiFi.begin(
        Credentials::ssid,
        Credentials::password);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi Connected");
    Serial.println(WiFi.localIP());
}

bool WifiManager::isConnected()
{
    return WiFi.status() == WL_CONNECTED;
}