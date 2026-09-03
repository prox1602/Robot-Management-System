#pragma once
#include "ISignal.h"
#include <vector>
#include <functional>

template <typename T>
class Signal : public ISignal
{
protected:
    std::vector<std::function<void(T)>> _callbacks;

public:
    Signal(const String& name) : ISignal(name) {}

    void addCallback(std::function<void(T)> callback)
    {
        _callbacks.push_back(callback);
    }

    void emit(T payload)
    {
        for(auto& cb : _callbacks)
        {
            if(cb)
                cb(payload);
        }
    }

    void clear()
    {
        _callbacks.clear();
    }
};