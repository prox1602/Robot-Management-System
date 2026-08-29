#include "DeviceController.h"

IPost::IPost(String name) : _Name(name)
{
    DeviceController::getInstance().addPost(this);
}