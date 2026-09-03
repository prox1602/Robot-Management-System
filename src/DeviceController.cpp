#include "DeviceController.h"

DeviceController& DeviceController::getInstance()
{
    static DeviceController instance;
    return instance;
}

void DeviceController::addController(IController* controller)
{
    _Controllers.push_back(controller);
}

void DeviceController::addService(IService* service)
{
    _Services.push_back(service);
}

void DeviceController::addBuffer(IBuffer* buffer)
{
    _Buffers.push_back(buffer);
}

void DeviceController::addDataBase(IDataBase* database)
{
    _DataBases.push_back(database);
}

void DeviceController::addPost(IPost* post)
{
    _Posts.push_back(post);
}

void DeviceController::addSignal(ISignal* signal)
{
    _Signals.push_back(signal);
}

bool DeviceController::doesServiceExists(const String& name)
{
    for(auto* obj : _Services)
    {
        if(obj->getName() == name)
            return true;
    }

    return false;
}

bool DeviceController::doesBufferExists(const String& name)
{
    for(auto* bf : _Buffers)
    {
        if(bf->getName() == name)
            return true;
    }

    return false;
}

bool DeviceController::doesDataBaseExists(const String& name)
{
    for(auto* db : _DataBases)
    {
        if(db->getName() == name)
            return true;
    }

    return false;
}

bool DeviceController::doesPostExists(const String& name)
{
    for(auto* ps : _Posts)
    {
        if(ps->getName() == name)
            return true;
    }
    return false;
}

bool DeviceController::doesSignalExists(const String& name)
{
    for(auto* sig : _Signals)
    {
        if(sig->getName() == name)
            return true;
    }
    return false;   
}

bool DeviceController::doesTriggerExists(const String& name)
{
    for(auto* tr : _Signals)
    {
        if(tr->getName() == name && tr->isTrigger())
            return true;
    }
    return false;  
}

void DeviceController::addReaction(Reaction* reaction)
{
    _Reactions.push_back(reaction);
}

void DeviceController::setup()
{
    for(auto obj : _Controllers)
    {
        if(obj)
            obj->setup();
    }
}

void DeviceController::update()
{
    for(auto obj : _Controllers)
    {
        if(obj)
            obj->update();
    }

    for(auto obj : _Reactions)
    {
        if(obj)
            obj->update();
    }
}