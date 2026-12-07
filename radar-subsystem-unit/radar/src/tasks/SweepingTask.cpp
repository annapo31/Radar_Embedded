#include "SweepingTask.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/Logger.h"
#include <avr/sleep.h>

#define NUM_SECTORS 6
#define S1 1000
#define S2 500
#define D1 0.1
#define D2 0.2
#define POT_HYST 0.04

static int shownSector = 1;
static int lastDetSector = 0;
static unsigned long lastMoveTime = 0;
static int lastPotSector = 1;

static void sendDet(int sector, float dist) {
    Serial.print("sw:det=");
    Serial.print(sector);
    Serial.print(",");
    Serial.println(dist, 3);
}

void SweepingTask::wakeUp() {
}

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
        if (this->checkAndSetJustEntered()){
            Logger.log(F("[SWT] IDLE"));
            Serial.println("sw:state=IDLE");
            Serial.print("sw:sectors="); Serial.println(NUM_SECTORS);
            Serial.flush();
            pContext->setInIdle();
            pMotor->off();
        }
        if(pContext->isInDeepSleep()) {
                attachInterrupt(digitalPinToInterrupt(BT_START_PIN), wakeUp, RISING);

                set_sleep_mode(SLEEP_MODE_PWR_DOWN);
                sleep_enable();
                sleep_mode();

                sleep_disable();
                detachInterrupt(digitalPinToInterrupt(BT_START_PIN));
                pContext->setButtonStart();
            }

        if (pContext->isButtonStartPressed()){
            pMotor->on();
            pMotor->setPosition(0);
            currentPos = 0;
            currentSector = 1;
            direction = FORWARD;
            shownSector = 1;
            lastDetSector = 0;
            Serial.print("sw:sectors="); Serial.println(NUM_SECTORS);
            Serial.println("sw:clear");
            setState(WORKING);
        }
        break;
    }
    case WORKING: {      
        if (this->checkAndSetJustEntered()){
            Logger.log(F("[SWT] WORKING"));
            Serial.println("sw:state=WORKING");
            x = 1;
        }
        long dt = elapsedTimeInState();
        
        if (dt >= S1 * x) {
            x++;
            this->advanceSector();
        }
        
        pSonar->setTemperature(pTemp->getTemperature());
        float dist = pSonar->getDistance();

        if (dist <= D1 && dist > 0) {
            sendDet(shownSector, dist);
            pContext->setDetectionNear();
            setState(ALARM);
        } else if (dist <= D2 && dist > D1) {
            sendDet(shownSector, dist);
            lastDetSector = shownSector;
            pContext->setDetection();
            dirDetection = direction;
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
            Serial.println("sw:state=PRE_ALARM");
            detected = false;
            lastDirection = direction;
            x = 1;
        }

        if (elapsedTimeInState() >= S2 * x) {
            x++;
            this->advanceSector();
        }

        bool inverted = (direction != lastDirection);
        lastDirection = direction;

        if (inverted && direction == dirDetection) {
            if (!detected) {
                Serial.println("Go to WORKING");
                Serial.println("sw:clear");
                pContext->resetDetections();
                setState(WORKING);
                break;
            }
            detected = false;
        }

        pSonar->setTemperature(pTemp->getTemperature());
        float dist = pSonar->getDistance();

        if (dist <= D1 && dist > 0) {
            sendDet(shownSector, dist);
            pContext->setDetectionNear();
            setState(ALARM);
        } else if (dist > D1 && dist <= D2) {
            if (shownSector != lastDetSector) {
                sendDet(shownSector, dist);
                lastDetSector = shownSector;
            }
            pContext->setDetection();
            if (direction != dirDetection) {
                detected = true;
            }
        }
        break;
    }
    case ALARM: {
        if (this->checkAndSetJustEntered()){
            Logger.log(F("[SWT] ALARM"));
            Serial.println("sw:state=ALARM");
            lastPotSector = 0;
        }
        
        pSonar->setTemperature(pTemp->getTemperature());
        float dist = pSonar->getDistance();

        if (dist <= D1 && dist > 0) {
            sendDet(shownSector, dist);
            pContext->setDetectionNear();
        }

        pPot->sync();
        float pot = pPot->getValue();
        int sectorNumber = lastPotSector;

        float low  = (lastPotSector - 1) / (float)NUM_SECTORS;
        float high = lastPotSector / (float)NUM_SECTORS;
        if (lastPotSector < 1 || pot < low - POT_HYST || pot > high + POT_HYST) {
            sectorNumber = (int)(pot * NUM_SECTORS) + 1;
            if (sectorNumber < 1) sectorNumber = 1;
            if (sectorNumber > NUM_SECTORS) sectorNumber = NUM_SECTORS;
        }

        if (sectorNumber != lastPotSector) {
            lastPotSector = sectorNumber;
            pMotor->on();
            pMotor->setPosition(sectorNumber * (180 / NUM_SECTORS));
            Serial.print(F("sw:pot="));
            Serial.println(sectorNumber);
            pContext->setSector(sectorNumber);
        }
        
        if(pButtonReset->isPressed()){
            pContext->setButtonReset();
            pMotor->setPosition(0);
            currentPos = 0;
            currentSector = 1;
            direction = FORWARD;
            shownSector = 1;
            lastDetSector = 0;
            lastMoveTime = millis();
            Serial.println("sw:clear");
            setState(WORKING);
            break;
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

void SweepingTask::advanceSector() {
    shownSector = currentSector;
    lastDetSector = 0;

    if (this->direction == FORWARD) {
        pContext->setSector(currentSector);
        currentPos += 180/NUM_SECTORS;
        pMotor->setPosition(currentPos);
        Serial.print("sw:sector=");
        Serial.println(currentSector);
        currentSector++;
        if(currentSector == NUM_SECTORS + 1) {
            currentSector--;
            this->direction = BACKWARD;
        }
    } else if (this->direction == BACKWARD) {
        pContext->setSector(currentSector);
        currentPos -= 180/NUM_SECTORS;
        pMotor->setPosition(currentPos);
        Serial.print("sw:sector=");
        Serial.println(currentSector);
        currentSector--;
        if(currentSector == 0) {
            currentSector++;
            this->direction = FORWARD;
        }
    }
}
