#include "WifiManager.h"
#include <WiFi.h>
#include <Arduino.h>
#include "Credentials.h"

// Connect to the WiFi network using the credentials defined in the Credentials class
void WifiManager::connect()
{
    // If already connected, return immediately
    if (WiFi.status() == WL_CONNECTED)
    {
        return;
    }

    // Start the WiFi connection process with the provided SSID and password
    WiFi.begin(
        Credentials::ssid,
        Credentials::password);

    // Wait until the connection is established, checking the status every 500 milliseconds
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    // Once connected, print the local IP address to the Serial monitor
    Serial.println();
    Serial.println("WiFi Connected");
    Serial.println(WiFi.localIP());
}

// Check if the WiFi is currently connected
bool WifiManager::isConnected()
{
    // Return true if the WiFi status is connected, otherwise return false
    return WiFi.status() == WL_CONNECTED;
}