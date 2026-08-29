#pragma once
#include <Arduino.h>

class Timer
{
protected:
    unsigned long _oldTime;

public:
    Timer()
    {
        reset();
    }

    void reset()
    {
        _oldTime = millis();
    }

    unsigned long getDelta()
    {
        return millis() - _oldTime;
    }
};