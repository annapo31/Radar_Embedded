#ifndef __SONAR__
#define __SONAR__

#include "ProximitySensor.h"
#include "PresenceSensor.h"

#define NO_OBJ_DETECTED -1

// DA TOGLIERE PRESENCE
class Sonar: public ProximitySensor, public PresenceSensor {

public:  
  Sonar(int echoPin, int trigPin, long maxTime);
  float getDistance();
  bool isDetected();
  void setTemperature(float temp);  

private:
    const float vs = 331.5 + 0.6*20;
    float getSoundSpeed();
    
    float temperature;    
    int echoPin, trigPin;
    long timeOut;
};

#endif 
