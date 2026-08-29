#pragma once
#include "Alarm.h"
#include <functional>

class TaskAlarm : public Alarm
{
protected:
    std::function<void()> _action;

public:
    TaskAlarm(unsigned long limit, std::function<void()> action) : Alarm(limit)
    {
        _action = action;
    }

    void update()
    {
        if(ready())
        {
            if(_action) _action();
        }
    }
};