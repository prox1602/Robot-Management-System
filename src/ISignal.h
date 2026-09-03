#pragma once
#include <Arduino.h>

class ISignal
{
protected:
    String _Name;

public:
    ISignal(const String& name);

    virtual ~ISignal() = default;

    const String& getName() const
    {
        return _Name;
    }

    virtual bool isTrigger() const { return false; }
};
