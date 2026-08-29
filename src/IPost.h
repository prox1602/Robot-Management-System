#pragma once
#include <Arduino.h>
#include "DeviceController.h"

class IPost
{
    String _Name;

public:
    IPost(String name);

    virtual ~IPost() = default;

    String getName() const { return _Name; }
};