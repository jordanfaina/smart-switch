#pragma once
#include <Arduino.h>
#include <ESP32Servo.h>
#include "pins.h"

// Controller class to hold the state of the servo, light, button, and servo value. This class also has functions to initialize the device and toggle the light and servo based on button and wifi events.
class Controller
{
public:
    Servo servo;

    bool lightState = false;
    int buttonState = HIGH;
    int servoVal = 0;

    void initialize();
    void toggle(const char* source);
};