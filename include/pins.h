#pragma once
#include <Arduino.h>

// Pins namespace to hold all the pin numbers for the device. This allows for easy management of pin numbers in one place and makes it easier to change pin assignments in the future if needed.
namespace Pins {
    constexpr uint8_t photoPin = 21;
    constexpr uint8_t buttonPin = 23;
    constexpr uint8_t servoPin = 18;
    constexpr uint8_t ledPin = 2;
} 