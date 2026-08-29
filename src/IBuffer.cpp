#include "DeviceController.h"

IBuffer::IBuffer(String name) : _Name(name)
{
    DeviceController::getInstance().addBuffer(this);
}