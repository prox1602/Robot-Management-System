#pragma once
#include "Rythmer.h"
#include <functional>
#include <vector>

class SequenceRythmer : public Rythmer
{
protected:
    std::vector<std::function<void()>> _actions;

public:
    SequenceRythmer(const std::vector<unsigned long>& limits,
                    const std::vector<std::function<void()>>& actions)
                    : Rythmer(limits), _actions(actions) {}

    void update()
    {
        int currentIndex = orderNumber;

        if(ready())
        {
            if(currentIndex < _actions.size() && _actions[currentIndex])
            {
                _actions[currentIndex]();
            }
        }
    }
};