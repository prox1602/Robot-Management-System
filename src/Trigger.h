#pragma once
#include "ISignal.h"
#include <vector>
#include <functional>

class Trigger : public ISignal
{
protected:
    std::vector<std::function<void()>> _callbacks;

public:
    Trigger(const String& name) : ISignal(name) {}

    void addCallback(std::function<void()> callback)
    {
        _callbacks.push_back(callback);
    }

    void emit()
    {
        for(auto& cb : _callbacks)
        {
            if(cb)
                cb();
        }
    }

    void clear()
    {
        _callbacks.clear();
    }

    bool isTrigger() const override { return true; }
};  