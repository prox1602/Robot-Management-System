#include "DeviceController.h"

IService::IService(String name) : _Name(name)
{
    DeviceController::getInstance().addService(this);
}