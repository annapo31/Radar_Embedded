#include "tasks/DisplayTask.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/Logger.h"

#define S1 1000
#define S2 500
#define S3 200

DisplayTask::DisplayTask(Led* pLedRed, Led* pLedGreen, LiquidCrystal_I2C* lcd, Context* pContext): 
    pContext(pContext), pLedRed(pLedRed), pLedGreen(pLedGreen), lcd(lcd) {
    setState(IDLE);
}

void DisplayTask::tick(){
    switch (state) {
        case IDLE: {
            if (this->checkAndSetJustEntered()){
                Logger.log(F("[DT] IDLE"));
                pLedRed->switchOff();
                pLedGreen->switchOff();
                lcd->clear();
                lcd->noBacklight();
                lcd->noDisplay();
                pContext->setDeepSleep();
            }

            if (pContext->isButtonStartPressed()){
                setState(WORKING);
            }
            break;
        }
        case WORKING: {
            if (this->checkAndSetJustEntered()){
                Logger.log(F("[DT] WORKING"));
                pLedGreen->switchOn();
                pLedRed->switchOff();
                lcd->backlight();
                lcd->display();
                lcd->clear();
                x = 1;
            }

            long dt = elapsedTimeInState();

            if (dt >= S1 * x) {
                x++;
                lcd->clear();
                lcd->setCursor(10,2);
                lcd->print((String)pContext->getSector());
            }

            if (pContext->isDetection()){
                setState(PRE_ALARM);
            }
            if (pContext->isDetectionNear()){
                setState(ALARM);
            }
            if (pContext->isButtonStopPressed()){
                setState(IDLE);
            }
            break;
        }
        case PRE_ALARM: {
            if (this->checkAndSetJustEntered()){
                Logger.log(F("[DT] PRE_ALARM"));
                pLedRed->switchOn();
                lcd->clear();
                x = 1;
            }
            long dt = elapsedTimeInState();
            if (dt >= S2 * x) {
                x++;
                lcd->clear();
                lcd->setCursor(10,2);
                lcd->print((String)pContext->getSector());
                Serial.println(pContext->getSector());
                if(pContext->isDetection()) {
                    lcd->setCursor(4,3);
                    lcd->print("OBJ DETECTED");
                }
            }
            
            if (!pContext->isDetection() && !pContext->isDetectionNear()){
                setState(WORKING);
            }
            if (pContext->isDetectionNear()){
                setState(ALARM);
            }
            break;
        }
        case ALARM: {
            if (this->checkAndSetJustEntered()){
                Logger.log(F("[DT] ALARM"));
                lcd->clear();
                x = 1;
            }
            long dt = elapsedTimeInState();
            if (dt >= S3 * x) {
                x++;
                lcd->clear();
                lcd->setCursor(8, 1);
                lcd->print("ALARM");
                lcd->setCursor(10,2);
                lcd->print((String)pContext->getSector());
                if(pContext->isDetectionNear()) {
                    lcd->setCursor(4,3);
                    lcd->print("OBJ DETECTED");
                }
                pContext->resetDetections();

                if (pLedRed->isOn()) {
                    pLedRed->switchOff();
                } else {
                    pLedRed->switchOn();
                }
            }
            
            if (pContext->isButtonResetPressed()){
                setState(WORKING);
            }
        }
    }
}

void DisplayTask::setState(int s) {
    state = s;
    stateTimestamp = millis();
    justEntered = true;
}

long DisplayTask::elapsedTimeInState() {
    return millis() - stateTimestamp;
}

bool DisplayTask::checkAndSetJustEntered() {
    bool bak = justEntered;
    if (justEntered){
      justEntered = false;
    }
    return bak;
}