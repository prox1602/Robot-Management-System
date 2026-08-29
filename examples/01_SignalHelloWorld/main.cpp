#include "RobotManagementSystem.h"

class SerialController : public IController
{
  TaskAlarm _Alarm;

public:
  SerialController()
    : _Alarm(1000, []() { Serial.println("Hello world!"); })
  {

  }

  void setup() override
  {
    Serial.begin(9600);
  }

  void update() override
  {
    _Alarm.update();
  }
};


SerialController serialController;