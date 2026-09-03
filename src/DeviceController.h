#pragma once
#include <Arduino.h>
#include <vector>
#include "IController.h"
#include "Service.h"
#include "Buffer.h"
#include "DataBase.h"
#include "Post.h"
#include "Rythmer.h"
#include "TaskAlarm.h"
#include "SequenceRythmer.h"
#include "RMS_Signal.h"
#include "Trigger.h"
#include "Reaction.h"


class DeviceController
{
    std::vector<IController*> _Controllers;

    std::vector<IService*> _Services;

    std::vector<IBuffer*> _Buffers;

    std::vector<IDataBase*> _DataBases;

    std::vector<IPost*> _Posts;

    std::vector<ISignal*> _Signals;

    std::vector<Reaction*> _Reactions;

    DeviceController() = default;

public:

    static DeviceController& getInstance();

    void addController(IController* controller);
    void addService(IService* service);
    void addBuffer(IBuffer* buffer);
    void addDataBase(IDataBase* database);
    void addPost(IPost* post);

    void addSignal(ISignal* signal);
    void addReaction(Reaction* reaction);


    template <typename T>
    Service<T>* createService(const String& name)
    {
        return new Service<T> (name);
    }

    template <typename T>
    Service<T>* getService(const String& name)
    {
        for(auto* srv : _Services)
        {
            if(srv->getName() == name)
                return static_cast<Service<T>*>(srv);
        }

        return nullptr;
    }

    bool doesServiceExists(const String& name);

    template <typename T>
    Service<T>* getServiceOrCreate(const String& name)
    {
        if(doesServiceExists(name))
        {
            return getService<T>(name);
        }
        else return createService<T>(name);
    }

    template <typename T>
    Buffer<T>* createBuffer(const String& name)
    {
        return new Buffer<T> (name);
    }

    template <typename T>
    Buffer<T>* getBuffer(const String& name)
    {
        for(auto* bf : _Buffers)
        {
            if(bf->getName() == name)
                return static_cast<Buffer<T>*>(bf);
        }

        return nullptr;
    }

    bool doesBufferExists(const String& name);

    template <typename T>
    Buffer<T>* getBufferOrCreate(const String& name)
    {
        if(doesBufferExists(name))
        {
            return getBuffer<T>(name);
        }
        else return createBuffer<T>(name);
    }

    template <typename T>
    DataBase<T>* createDataBase(const String& name)
    {
        return new DataBase<T> (name);
    }

    template <typename T>
    DataBase<T>* getDataBase(const String& name)
    {
        for(auto* db : _DataBases)
        {
            if(db->getName() == name)
                return static_cast<DataBase<T>*>(db);
        }

        return nullptr;
    }

    bool doesDataBaseExists(const String& name);

    template <typename T>
    DataBase<T>* getDataBaseOrCreate(const String& name)
    {
        if(doesDataBaseExists(name))
        {
            return getDataBase<T>(name);
        }
        else return createDataBase<T>(name);
    }

    template <typename T>
    Post<T>* createPost(const String& name)
    {
        return new Post<T>(name);
    }

    template <typename T>
    Post<T>* getPost(const String& name)
    {
        for(auto* ps : _Posts)
        {
            if(ps->getName() == name)
                return static_cast<Post<T>*>(ps);
        }

        return nullptr;
    }

    bool doesPostExists(const String& name);

    template <typename T>
    Post<T>* getPostOrCreate(const String& name)
    {
        if(doesPostExists(name))
        {
            return getPost<T>(name);
        }
        else return createPost<T>(name);
    }

    template <typename T>
    Signal<T>* createSignal(const String& name)
    {
        return new Signal<T>(name);
    }

    template <typename T>
    Signal<T>* getSignal(const String& name)
    {
        for(auto* sig : _Signals)
        {
            if(sig->getName() == name)
                return static_cast<Signal<T>*>(sig);
        }

        return nullptr;
    }

    bool doesSignalExists(const String& name);

    template <typename T>
    Signal<T>* getSignalOrCreate(const String& name)
    {
        if(doesSignalExists(name))
            return getSignal<T>(name);
        else return createSignal<T>(name);
    }

    Trigger* createTrigger(const String& name)
    {
        return new Trigger(name);
    }

    Trigger* getTrigger(const String& name)
    {
        for(auto* tr : _Signals)
        {
            if(tr->getName() == name && tr->isTrigger())
                return static_cast<Trigger*>(tr);
        }

        return  nullptr;
    }

    bool doesTriggerExists(const String& name);

    Trigger* getTriggerOrCreate(const String& name)
    {
        if(doesTriggerExists(name))
            return getTrigger(name);
        else return createTrigger(name);
    }

    void setup();

    void update();
};