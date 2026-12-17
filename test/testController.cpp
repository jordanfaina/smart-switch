#include <Arduino.h>
#include <unity.h>
#include "Controller.h"

// Test to verify that the Controller class initializes with the expected default values
void test_controller_defaults()
{
    // Create an instance of the Controller class
    Controller controller;

    // Verify that the light state is initially off
    TEST_ASSERT_FALSE(controller.lightState);
    // Verify that the button state is initially HIGH (not pressed)
    TEST_ASSERT_EQUAL(HIGH, controller.buttonState);
    // Verify that the servo value is initially 0
    TEST_ASSERT_EQUAL(0, controller.servoVal);
}

void setup()
{
    // Initialize the Unity Test Framework
    UNITY_BEGIN();

    // Run the test for Controller defaults
    RUN_TEST(test_controller_defaults);

    // End the Unity Test Framework
    UNITY_END();
}

// The loop function is required by the Arduino framework but is not used in this test
void loop()
{
}