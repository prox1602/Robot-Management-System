#pragma once
#include <Arduino.h>

class IBuffer
{
    String _Name;

public:
    IBuffer(String name);

    virtual ~IBuffer() = default;

    String getName() const { return _Name; }
};