#pragma once

class IController
{
public:
    IController();

    virtual ~IController() = default;

    virtual void setup() {};

    virtual void update() {};
};