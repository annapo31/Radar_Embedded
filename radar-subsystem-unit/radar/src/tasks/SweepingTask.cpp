#include "SweepingTask.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/Logger.h"

#define NUM_SECTORS 6
#define S1 1000
#define S2 500
#define D1 0.1
#define D2 0.2


SweepingTask::SweepingTask(
    Button* pButtonStart, Button* pButtonStop, Button* pButtonReset,
    ServoMotor* pMotor, Sonar* pSonar, Pot* pPot, TempSensor* pTemp,
    Context* pContext
    ): 
    pMotor(pMotor), pButtonStart(pButtonStart), pContext(pContext),
    pButtonStop(pButtonStop), pButtonReset(pButtonReset), pTemp(pTemp),
    pPot(pPot), pSonar(pSonar)
    {
    setState(IDLE);
}
  
void SweepingTask::tick(){
    switch (state){    
    case IDLE: {
        // METTI IN DEEP SLEEP
        if (this->checkAndSetJustEntered()){
            Logger.log(F("[SWT] IDLE"));
            pMotor->off();
        }
        if (pButtonStart->isPressed()){
            pContext->setButtonStart();
            pMotor->on();
            pMotor->setPosition(0);
            currentPos = 0;
            currentSector = 0;
            direction = FORWARD;
            setState(WORKING);
        }
        break;
    }
    case WORKING: {      
        if (this->checkAndSetJustEntered()){
            Logger.log(F("[SWT] WORKING"));
            x = 0;
        }
        long dt = elapsedTimeInState();
        
        if (dt >= S1 * x) {
            x++;
            if(direction == FORWARD) {
                currentPos += 180/NUM_SECTORS;
                currentSector++;
                pContext->setSector(currentSector);
                if(currentPos == 180) {
                    direction = BACKWARD;
                }
            } else {
                currentPos -= 180/NUM_SECTORS;
                pContext->setSector(currentSector);
                currentSector--;
                if(currentPos == 0) {
                    direction = FORWARD;
                }
            }
            
            pMotor->setPosition(currentPos);
        }
        
        pSonar->setTemperature(pTemp->getTemperature());
        float dist = pSonar->getDistance();
        if (dist <= D1 && dist > 0) {
            Serial.println("SONO IN ALARM");
            pContext->setDetectionNear();
            setState(ALARM);
        } else if (dist <= D2 && dist > D1) {
            Serial.println("SONO IN PRE ALARM");
            pContext->setDetection();
            setState(PRE_ALARM);
        }

        if (pButtonStop->isPressed()){
            pContext->setButtonStop();
            setState(IDLE);
        }

        break;       
    }
    case PRE_ALARM: {
        if (this->checkAndSetJustEntered()){
            Logger.log(F("[SWT] PRE_ALARM"));
            x = 0;
        }
        long dt = elapsedTimeInState();
        
        if (dt >= S2 * x) {
            x++;
            if(direction == FORWARD) {
                currentPos += 180/NUM_SECTORS;
                currentSector++;
                pContext->setSector(currentSector);
                if(currentPos == 180) {
                    direction = BACKWARD;
                }
            } else {
                currentPos -= 180/NUM_SECTORS;
                pContext->setSector(currentSector);
                currentSector--;
                if(currentPos == 0) {
                    direction = FORWARD;
                }
            }
            
            pMotor->setPosition(currentPos);
        }

        pSonar->setTemperature(pTemp->getTemperature());
        float dist = pSonar->getDistance();
        if (dist <= D1 && dist > 0) {
            Serial.println("SONO IN ALARM");
            pContext->setDetectionNear();
            setState(ALARM);
        } else if (dist > D2 || dist < 0) {
            Serial.println("SONO IN WORKING");
            pContext->resetDetections();
            setState(WORKING);
        }

        break;
    }
    case ALARM: {
        if (this->checkAndSetJustEntered()){
            Logger.log(F("[SWT] ALARM"));
        }

        if(pButtonReset->isPressed()){
            pContext->setButtonReset();
            pMotor->setPosition(0);
            currentPos = 0;
            direction = FORWARD;
            setState(WORKING);
        }

        break;
    }
    }
}

void SweepingTask::setState(int s){
    state = s;
    stateTimestamp = millis();
    justEntered = true;
}

long SweepingTask::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool SweepingTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
      justEntered = false;
    }
    return bak;
}
/*
bool SweepingTask::detection(float distance) {
    pContext->resetDetections();
    if(distance >= 0.01) {
        if (distance <= D1) {
            pContext->setDetectionNear();
            Serial.println("OGGETOOOOOOOOOOOO");
            Serial.println(distance, 4);
            return true;
        } else if(distance <= D2) {
            pContext->setDetection();
            Serial.println("OGGETOOOOOOOOOOOO");
            Serial.println(distance);
            return true;
        }
    }
    return false;
}
*/