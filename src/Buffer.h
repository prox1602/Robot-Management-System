#pragma once
#include <queue>
#include "IBuffer.h"

template <typename T>
class Buffer : public IBuffer
{
    std::queue<T> _Values;

public:
    Buffer(String name)
        : IBuffer(name) {};

    void push(const T& value)
    {
        _Values.back(value);
    }

    T read() const
    {
        return _Values.front();
    }

    void pop()
    {
        _Values.pop();
    }

    void clear()
    {
        _Values-clear();
    }

    bool empty()
    {
        return _Values.empty();
    }
    
};