#include <Arduino.h>

#include "Initialize.h"
#include "Controller.h"
#include "WifiManager.h"
#include "MQTTManager.h"
#include "Pins.h"

// Triple flash the LED to indicate the program has started and the device is ready for setup. A triple flash is commonly used in embedded systems to indicate a state change clearly without a UI. In this case, it signals that the device has booted up and is ready for the user to interact with it by pressing the button to proceed with the initialization process.
void Initialize::tripleFlash()
{
  for (int i = 0; i < 3; i++)
  {
    digitalWrite(Pins::ledPin, HIGH);
    delay(100);

    digitalWrite(Pins::ledPin, LOW);
    delay(100);
  }
}

// Initialize the device by setting the servo to its initial position, waiting for the user to press the button, and then reading the light level to set the LED accordingly.
void Initialize::run(Controller &controller)
{

  // Connect to Wi-Fi and MQTT broker before proceeding with the rest of the initialization. This ensures that the device is connected to the network and can communicate with the MQTT broker before it starts reading sensor data or waiting for user input.
  WifiManager::connect();

  MQTTManager::begin();
  MQTTManager::connect();

  // Set the servo to its initial position (0 degrees)
  Serial.println("Setting servo");
  controller.servo.write(controller.servoVal);

  // First triple flash to indicate the device is ready to be placed over the switch
  tripleFlash();

  // Wait for user input to verify the device is placed over the switch before proceeding. This allows the user to set the device over the switch before reading the light level and setting the LED accordingly.
  Serial.println("Waiting for button input...");

  while (true)
  {
    controller.buttonState =
        digitalRead(Pins::buttonPin);

    if (controller.buttonState == LOW)
    {
      break;
    }
  }

  // After the button is pressed, the light level is read to determine if the room is lit or not, and the LED is set accordingly.
  int light = analogRead(Pins::photoPin);

  controller.lightState = (light > 5);

  Serial.print("Light level: ");
  Serial.println(light);

  if (controller.lightState)
  {
    Serial.println("Room is lit");
  }
  else
  {
    Serial.println("Room is not lit");
  }

  delay(100);

    if (controller.lightState)
  {
    digitalWrite(Pins::ledPin, LOW);
    Serial.println("Switch is on");
  }
  else
  {
    digitalWrite(Pins::ledPin, HIGH);
    Serial.println("Switch is off");
  }

  // Triple flash again to indicate that the initialization process is complete and the device is ready for normal operation
  tripleFlash();
}

/*

#include <Arduino.h>
#include <ESP32Servo.h>
#include "initialize.h"
#include "pins.h"

// Triple flash the LED to indicate the program has started and the device is ready for setup
void Initialize::tripleFlash() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(Pins::ledPin, HIGH);
    delay(100);
    digitalWrite(Pins::ledPin, LOW);
    delay(100);
  }
}

// Initialize the device by setting the servo to its initial position, waiting for the user to press the button, and then reading the light level to set the LED accordingly.
void Initialize::initialize() {
  tripleFlash();
  Serial.println("Setting servo");
  myservo.write(servoVal);

    // Wait for button input before proceeding. This allowes the user to set the device over the switch before reading the light level and setting the LED accordingly.
  Serial.println("Waiting for button input...");
  while (true) {
    buttonState = digitalRead(Pins::buttonPin);
    if (buttonState == LOW) {
      break;
    }
  }

  tripleFlash();

  int light = analogRead(Pins::photoPin);
  bool lightState = false; // Default value of false inicates the room is not lit, and the LED will be turned on to indicate this. If the light level is above the threshold of 5, the room is considered lit, and the LED will be turned off.
  if (light > 5) {
    lightState = true;
    Serial.println("Room is lit");
  } else {
    Serial.println("Room is not lit");
  }
  delay(100);
  if (lightState) {
    digitalWrite(Pins::ledPin, LOW);
    Serial.println("Switch is on");
  } else {
    digitalWrite(Pins::ledPin, HIGH);
    Serial.println("Switch is off");
  }
}

*/