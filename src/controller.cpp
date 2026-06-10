#include "Controller.h"
#include "Initialize.h"
#include "Toggle.h"

// Initialized the toggle functions that call the respective functions in the toggle class. The controller class holds the state of the servo, light, button, and servo value
void Controller::initialize()
{
    Initialize::run(*this);
}

// Determines if the toggle was triggered by a button press or a wifi event, and calls the respective function
void Controller::toggle(const char* source)
{
    Toggle::run(*this, source);
}