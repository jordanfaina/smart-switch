#pragma once
#include <Arduino.h>
#include <ESP32Servo.h>
#include "pins.h"
#include "controller.h"

// Toggle class to handle toggling the light and servo based on button and wifi events
// There is a button and wifi toggle, each with their own payload function to handle the specific json payload that is sent to the MariaDB server for tracking how the device was trigger. 
class Toggle
{
public:
    static void run(Controller& controller, const char* source);
    static void buttonToggle(Controller& controller);
    static void buttonPayload(Controller& controller);
    static void wifiToggle(Controller& controller);
    static void wifiPayload(Controller& controller);
};
