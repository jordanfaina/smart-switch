#include <Arduino.h>
#include "Controller.h"
#include "MQTTManager.h"
#include "Pins.h"

Controller controller;

// The main setup function initializes the servo, sets the pin modes for the LED and button, and calls the controller's initialize function to set up the MQTT connection and subscribe to topics. 
// This function is required by the Arduino framework and is called once when the device boots up
void setup()
{
    Serial.begin(9600);

    controller.servo.attach(Pins::servoPin);

    pinMode(Pins::ledPin, OUTPUT);
    pinMode(Pins::buttonPin, INPUT_PULLUP);

    MQTTManager::setController(
        &controller);

    controller.initialize();
}

// The main loop function continuously checks the state of the button and calls the controller's toggle function if the button is pressed
// This function is required by the Arduino framework and runs in an infinite loop after setup() is called
void loop()
{

  MQTTManager::loop();
  
    controller.buttonState = digitalRead(Pins::buttonPin);

    if (controller.buttonState == LOW)
    {
        controller.toggle("BUTTON");
        delay(500);
    }
}
