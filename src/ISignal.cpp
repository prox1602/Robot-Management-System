#include "ISignal.h"
#include "DeviceController.h"

ISignal::ISignal(const String& name) : _Name(name)
{
    DeviceController::getInstance().addSignal(this);
}