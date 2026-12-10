#ifndef __SWEEPING_TASK__
#define __SWEEPING_TASK__

#include "kernel/Task.h"
#include "devices/ServoMotor.h"
#include "devices/Button.h"
#include "devices/Sonar.h"
#include "devices/Pot.h"
#include "devices/TempSensor.h"
#include "model/Context.h"
#include <Arduino.h>

class SweepingTask: public Task {

public:
  SweepingTask(
    Button* pButtonStart, Button* pButtonStop, Button* pButtonReset,
    ServoMotor* pMotor, Sonar* pSonar, Pot* pPot, TempSensor* pTemp, Context* pContext
  ); 
  void tick();
  static void wakeUp();

private:  
  void setState(int state);
  long elapsedTimeInState();
  void log(const String& msg);
  void advanceSector();
  
  bool checkAndSetJustEntered();
  
  enum { IDLE, WORKING, PRE_ALARM, ALARM } state;
  enum { FORWARD, BACKWARD } direction, dirDetection, lastDirection;
  long stateTimestamp;
  bool justEntered;

  Button* pButtonStart;
  Button* pButtonStop;
  Button* pButtonReset;
  ServoMotor* pMotor;
  Sonar* pSonar;
  Pot* pPot;
  TempSensor* pTemp;
  Context* pContext;

  int currentPos;
  int currentSector;
  bool toBeStopped;
  long x;
  bool detected;

};

#endif