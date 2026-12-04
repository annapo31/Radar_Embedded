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
//vesrione GM
        if (pContext->isButtonStartPressed()){
            pMotor->on();
            pMotor->setPosition(0);
            currentPos = 0;
            currentSector = 1;
            direction = FORWARD;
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
            Serial.println("SONO IN ALARM");
            pContext->setDetectionNear();
            setState(ALARM);
        } else if (dist <= D2 && dist > D1) {
            Serial.println("SONO IN PRE ALARM");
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

    // rilevo l'inversione di direzione avvenuta in advanceSector()
    bool inverted = (direction != lastDirection);
    lastDirection = direction;

    // la direzione è tornata quella di rilevamento: il passaggio di controllo è finito
    if (inverted && direction == dirDetection) {
        if (!detected) {
            Serial.println("SONO IN WORKING");
            pContext->resetDetections();
            setState(WORKING);
            break;
        }
        detected = false;   // nuovo giro di controllo
    }

    pSonar->setTemperature(pTemp->getTemperature());
    float dist = pSonar->getDistance();

    if (dist <= D1 && dist > 0) {
        Serial.println("SONO IN ALARM");
        pContext->setDetectionNear();
        setState(ALARM);
    } else if (dist > D1 && dist <= D2) {
        pContext->setDetection();
        if (direction != dirDetection) {
            detected = true;
        }
    }

    break;
}
    /*case PRE_ALARM: {
        if (this->checkAndSetJustEntered()){
            Logger.log(F("[SWT] PRE_ALARM"));
            detected = false;
            x = 1;
        }
        long dt = elapsedTimeInState();
        
        if (dt >= S2 * x) {
            x++;            
            this->advanceSector();
        }

        pSonar->setTemperature(pTemp->getTemperature());
        float dist = pSonar->getDistance();

        if (dist >= D1 && dist <= D2) {
            pContext->setDetection();
            if(direction != dirDetection) {
                detected = true;
                dirDetection = direction;
            }
        }
        
        if (dist <= D1 && dist > 0) {
            Serial.println("SONO IN ALARM");
            pContext->setDetectionNear();
            setState(ALARM);
        } else if (dist > D2 || dist < 0) {
            if (direction != dirDetection) {
                if (dirDetection == FORWARD) {
                    if(currentSector == 1 && detected == false) {
                        Serial.println("SONO IN WORKING");
                        pContext->resetDetections();
                        setState(WORKING);
                    }
                }
            }
        }

        break;
    }*/
    case ALARM: {
        if (this->checkAndSetJustEntered()){
            Logger.log(F("[SWT] ALARM"));
            Serial.println("sw:state=ALARM");
        }

        if(pButtonReset->isPressed()){
            pContext->setButtonReset();
            pMotor->setPosition(0);
            currentPos = 0;
            currentSector = 1;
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

void SweepingTask::advanceSector() {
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
