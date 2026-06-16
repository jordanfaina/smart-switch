#include <Arduino.h>
#include <unity.h>
#include "Controller.h"
#include "Toggle.h"

// Test to verify that the Toggle class correctly toggles the light state and updates the servo value when the source is "BUTTON"
void test_toggle_turns_light_on()
{
    // Create an instance of the Controller class
    Controller controller;

    // Set initial state to light off and servo value to 0
    controller.lightState = false;
    controller.servoVal = 0;

    // Call the Toggle function with "BUTTON" as the source
    Toggle::run(controller, "BUTTON");

    // Verify that the light state is now on and the servo value is set to 35
    TEST_ASSERT_TRUE(controller.lightState);
    TEST_ASSERT_EQUAL(35, controller.servoVal);
}

// Test to verify that the Toggle class correctly toggles the light state and updates the servo value when the source is "BUTTON" again (turning it off)
void test_toggle_turns_light_off()
{
    // Create an instance of the Controller class
    Controller controller;

    // Set initial state to light on and servo value to 35
    controller.lightState = true;
    controller.servoVal = 35;

    // Call the Toggle function with "BUTTON" as the source
    Toggle::run(controller, "BUTTON");

    // Verify that the light state is now off and the servo value is set to 0
    TEST_ASSERT_FALSE(controller.lightState);
    TEST_ASSERT_EQUAL(0, controller.servoVal);
}

void setup()
{
    // Initialize the Unity Test Framework
    UNITY_BEGIN();

    // Run the tests for Toggle functionality
    RUN_TEST(test_toggle_turns_light_on);
    RUN_TEST(test_toggle_turns_light_off);

    // End the Unity Test Framework
    UNITY_END();
}

// The loop function is required by the Arduino framework but is not used in this test
void loop()
{
}