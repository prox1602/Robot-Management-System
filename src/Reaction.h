#pragma once
#include <Arduino.h>
#include <functional>

enum class ReactionMode
{
    CONTINUOUS,
    ON_RISING_EDGE,
    ONE_SHOT
};

class Reaction
{
    //String _Name;

    std::function<bool()> _Condition;
    std::function<void()> _Action;

    ReactionMode _Mode;

    bool _lastState = false;
    bool _hasExecuted = false;

public:
    Reaction(std::function<bool()> condition, std::function<void()> action, ReactionMode mode = ReactionMode::ON_RISING_EDGE)
        : _Condition(condition), _Action(action), _Mode(mode) {}

    void update()
    {
        if(_Mode == ReactionMode::ONE_SHOT && _hasExecuted)
            return;

        bool currentState = _Condition && _Condition();
        
        if(currentState)
        {
            if( (_Mode == ReactionMode::CONTINUOUS) ||
                (_Mode == ReactionMode::ON_RISING_EDGE && !_lastState) ||
                (_Mode == ReactionMode::ONE_SHOT && !_hasExecuted)  )
            {
                if(_Action)
                    _Action();
                
                _hasExecuted = true;
            }

        }

        _lastState = currentState;
    }
};