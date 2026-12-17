#pragma once

// WifiManager class to handle all wifi related functionality, including connecting to the wifi network and checking the connection status.
class WifiManager
{
public:
    static void connect();
    static bool isConnected();
};