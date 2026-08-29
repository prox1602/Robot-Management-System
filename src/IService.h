#pragma once
#include <Arduino.h>
#include "DeviceController.h"

class IService
{
    String _Name;

public:
    IService(String name);

    virtual ~IService() = default;
    
    String getName() const { return _Name; }
};