#pragma once
#include "IPost.h"
#include <map>

template <typename T>
class Post : public IPost
{
    std::map<String, T> _Messages;

public:
    Post(String name) : IPost(name) {};

    void join(String name, T welcome)
    {
        _Messages.insert({name, welcome});
    }

    void message(String author, T message)
    {
        _Messages[author] = message;
    }

    bool read(String interlocutor, T& outMessage) const
    {
        auto it = _Messages.find(interlocutor);
        if(it != _Messages.end())
        {
            outMessage = it->second;
            return true;
        }

        return false;
    }

    void leave(const String& name)
    {
        _Messages.erase(name);
    }

    bool empty() const
    {
        return _Messages.empty();
    }
};