#ifndef __DISPLAY_TASK__
#define __DISPLAY_TASK__

#include "kernel/Task.h"
#include "model/Context.h"
#include "devices/Led.h"
#include "LiquidCrystal_I2C.h"
#include <Arduino.h>

class DisplayTask: public Task {

public:
    DisplayTask(Led* pLedRed, Led* pLedGreen, LiquidCrystal_I2C* lcd, Context* pContext);
    void tick();

private:
    void setState(int state);
    long elapsedTimeInState();
    //void log(const String& msg);
  
    bool checkAndSetJustEntered();
  
    enum { IDLE, WORKING, PRE_ALARM, ALARM } state;
    long stateTimestamp;
    bool justEntered;
    long x;

    Led* pLedRed;
    Led* pLedGreen;
    Context* pContext;
    LiquidCrystal_I2C* lcd;
};

#endif