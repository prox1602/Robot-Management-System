#include "DeviceController.h"

IController::IController()
{
    DeviceController::getInstance().addController(this);
}
