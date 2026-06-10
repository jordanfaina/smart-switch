#pragma once
#include <Arduino.h>
#include <ESP32Servo.h>
#include "pins.h"
#include "controller.h"

// Initialize class to handle the initialization process of the device
class Initialize
{
public:
    static void run(Controller& controller);

private:
    static void tripleFlash();
};

/*
class Initialize {
public:
    Servo myservo;
    int buttonState;
    int lastButtonState = 0;
    int servoVal = 0;
    bool lightState;
    void tripleFlash();
    void initialize();
};
*/