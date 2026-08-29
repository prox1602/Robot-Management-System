#pragma once
#include "Alarm.h"
#include <vector>

class Rythmer : protected Timer
{
protected:
    std::vector<unsigned long> _limits;

    int orderNumber;
public:
    Rythmer(const std::vector<unsigned long>& limits) : Timer()
    {
        _limits = limits;
        orderNumber = 0;
    }

    bool ready()
    {
        if(_limits.empty()) return false;

        if(getDelta() >= _limits[orderNumber])
        {
            reset();

            orderNumber++;

            if(orderNumber >= _limits.size())
                orderNumber = 0;

            return true;
        }
        else return false;
    }

};