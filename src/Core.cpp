#include "DeviceController.h"

void setup()
{
    DeviceController::getInstance().setup();
}

void loop()
{
    DeviceController::getInstance().update();
}