#include <Arduino.h>
#include <unity.h>
#include "Controller.h"

void test_controller_defaults()
{
    Controller controller;

    TEST_ASSERT_FALSE(controller.lightState);
    TEST_ASSERT_EQUAL(HIGH, controller.buttonState);
    TEST_ASSERT_EQUAL(0, controller.servoVal);
}

void setup()
{
    UNITY_BEGIN();

    RUN_TEST(test_controller_defaults);

    UNITY_END();
}

void loop()
{
}