#include <Arduino.h>
#include "toggle.h"
#include "MQTTManager.h"
#include "pins.h"


// Toggle class to handle toggling the light and servo based on button and wifi events
// There is a button and wifi toggle, each with their own payload function to handle the specific json payload that is sent to the MariaDB server for tracking how the device was triggered.
// Only implemented the button toggle for now, but the wifi toggle can be implemented in a similar way by calling the wifiPayload function in the MQTTManager when a specific topic is received. This is a planned update. 
void Toggle::run(Controller &controller, const char *source)
{
  controller.lightState = !controller.lightState;

  controller.servoVal = abs(controller.servoVal - 55);
  controller.servo.write(controller.servoVal);

  digitalWrite(Pins::ledPin, controller.lightState ? LOW : HIGH);

  String payload =
      "{"
      "\"device_id\":\"ESP32-01\","
      "\"servo_pos\":\"" +
      String(controller.servoVal == 0 ? "DOWN" : "UP") +
      "\","
      "\"light_state\":" +
      String(controller.lightState ? "true" : "false") +
      ","
      "\"trigger_source\":\"" +
      String(source) +
      "\""
      "}";

  MQTTManager::publish("edge_device/data_logs", payload.c_str());
}

/*
void Toggle::toggle() {
  lightState = !lightState;

  servoVal = abs(servoVal - 33);
  myservo.write(servoVal);

  if (lightState) {
    digitalWrite(Pins::ledPin, LOW);
    Serial.println("Switch is on");
  } else {
    digitalWrite(Pins::ledPin, HIGH);
    Serial.println("Switch is off");
  }
}
  */