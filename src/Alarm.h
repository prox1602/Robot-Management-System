#pragma once
#include "Timer.h"

class Alarm : protected Timer
{
protected:
    unsigned long _limit;

public:
    Alarm(unsigned long limit) : Timer()
    {
        _limit = limit;
    }

    bool ready()
    {
        if(getDelta() >= _limit)
        {
            reset();
            return true;
        }
        else return false;
    }
};