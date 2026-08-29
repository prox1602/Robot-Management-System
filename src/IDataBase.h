#pragma once
#include <Arduino.h>

class IDataBase
{
    String _Name;

public:
    IDataBase(String name);

    virtual ~IDataBase() = default;

    String getName() const { return _Name; }
};