#include "DeviceController.h"

IDataBase::IDataBase(String name) : _Name(name)
{
    DeviceController::getInstance().addDataBase(this);
}
