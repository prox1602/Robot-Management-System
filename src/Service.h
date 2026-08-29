#pragma once
#include "IService.h"

template <typename T>
class Service : public IService
{
    T _Value;

public:
    Service(String name, T initialValue = T())
        : IService(name), _Value(initialValue) {};

    void publish(const T& val)
    {
        _Value = val;
    }

    T read() const
    {
        return _Value;
    }
    
};