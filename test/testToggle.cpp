#include <Arduino.h>
#include <unity.h>
#include "Controller.h"
#include "Toggle.h"

void test_toggle_turns_light_on()
{
    Controller controller;

    controller.lightState = false;
    controller.servoVal = 0;

    Toggle::run(controller, "BUTTON");

    TEST_ASSERT_TRUE(controller.lightState);
    TEST_ASSERT_EQUAL(55, controller.servoVal);
}

void test_toggle_turns_light_off()
{
    Controller controller;

    controller.lightState = true;
    controller.servoVal = 55;

    Toggle::run(controller, "BUTTON");

    TEST_ASSERT_FALSE(controller.lightState);
    TEST_ASSERT_EQUAL(0, controller.servoVal);
}

void setup()
{
    UNITY_BEGIN();

    RUN_TEST(test_toggle_turns_light_on);
    RUN_TEST(test_toggle_turns_light_off);

    UNITY_END();
}

void loop()
{
}