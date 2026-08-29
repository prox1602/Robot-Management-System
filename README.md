# Robot Management System (RMS)

![Version](https://img.shields.io/badge/version-1.0.0-blue.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)
![Framework](https://img.shields.io/badge/framework-Arduino%20%7C%20PlatformIO-orange.svg)

A lightweight, object-oriented framework for ESP32 and embedded C++ applications. RMS abstracts away the standard `setup()` and `loop()` boilerplate, providing a clean **Inversion of Control (IoC)** architecture for building highly decoupled robotic systems.

## Key Features

* **Inversion of Control:** Encapsulate your hardware logic inside autonomous `IController` classes. Controllers handle their own registration and lifecycle via a centralized system manager.
* **Asynchronous Task Scheduling:** Built-in temporal tools (`TaskAlarm`, `SequenceRythmer`) provide robust, non-blocking execution of cyclical or sequential tasks without halting the main thread.
* **Decoupled Architecture:** Independent modules can seamlessly exchange telemetry and state data using the thread-safe `Service` mechanism, ensuring zero direct dependencies between hardware components.

## Core Components

* **`IController`** - The base interface defining the modular structure. Implements optional `setup()` and `update()` virtual routines.
* **`DeviceController`** - The core Singleton manager that dynamically resolves dependencies and drives the lifecycle of all registered components.
* **`TaskAlarm`** - A utility for asynchronous, periodic lambda execution.
* **`Service<T>`** - An abstract, type-safe data container facilitating state sharing across unlinked controllers.

## Quick Start

The true power of RMS lies in its decoupled architecture. Below is an example of two independent controllers communicating via a shared `Service`, without any direct dependencies. 

The framework natively takes over the main runtime loop.

```cpp
#include <RobotManagementSystem.h>

// 1. Module publishing data (Demonstrating dynamic Service querying)
class MessageEmitter : public IController
{
private:
    Alarm _alarm;

public:
    MessageEmitter() : _alarm(1000) {}

    void setup() override
    {
        // Ensure the service exists in the system
        DeviceController::getInstance().getServiceOrCreate<String>("MessageService");
    }

    void update() override
    {
        if (_alarm.ready())
        {
            // Querying the Service dynamically on-the-fly
            DeviceController::getInstance().getService<String>("MessageService")->publish("Hello from RMS!");
        }
    }
};

// 2. Module reading data (Demonstrating cached Service pointer)
class SerialController : public IController
{
private:
    TaskAlarm _taskAlarm;
    Service<String>* _messageService;

public:
    SerialController()
        : _taskAlarm(500, [this]() { 
            // Using the cached pointer for maximum performance
            Serial.println(_messageService->read()); 
        })
    {}

    void setup() override
    {
        Serial.begin(9600);
        // Caching the pointer once during setup
        _messageService = DeviceController::getInstance().getServiceOrCreate<String>("MessageService");
    }

    void update() override
    {
        _taskAlarm.update();
    }
};

// Global instantiations seamlessly bind both modules to the RMS core
MessageEmitter messageEmitter;
SerialController serialController;
```

## Installation

**PlatformIO:**
Add the repository directly to your `platformio.ini` environment configuration:
```ini
lib_deps =
	[https://github.com/prox1602/Robot-Management-System.git](https://github.com/prox1602/Robot-Management-System.git)

```

**Arduino IDE:**
Download the repository as a `.zip` file and install via: `Sketch -> Include Library -> Add .ZIP Library...`

## Roadmap
RMS is under active development. Upcoming features include:
* **Signals & Triggers:** A robust Pub/Sub event system for instantaneous, interrupt-like communication between controllers.

## License
This project is licensed under the MIT License. Feel free to use, modify, and distribute it in your own projects.