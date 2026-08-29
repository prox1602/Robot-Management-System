#include "RobotManagementSystem.h"

class MessageEmiter : public IController
{
  Alarm alarm;

public:
  MessageEmiter() : alarm(1000) {};

  void setup() override
  {
    DeviceController::getInstance().getServiceOrCreate<String>("MessageService");
  }

  void update() override
  {
    if(alarm.ready())
    {
      DeviceController::getInstance().getService<String>("MessageService")->publish("Hello!");
    }
  }
};

class SerialController : public IController
{
  TaskAlarm _Alarm;
  Service<String>* messageService;

public:
  SerialController()
    : _Alarm(500, [this]() 
    {
      Serial.println(messageService->read()); 
    })
  {}

  void setup() override
  {
    Serial.begin(9600);

    messageService = DeviceController::getInstance().getServiceOrCreate<String>("MessageService");
  }

  void update() override
  {
    _Alarm.update();
  }
};

MessageEmiter messageEmiter;
SerialController serialController;