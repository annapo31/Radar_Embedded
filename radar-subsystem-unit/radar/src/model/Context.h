#ifndef __CONTEXT__
#define __CONTEXT__

class Context {

public:
  Context();

  void setInIdle();
  void setButtonStart();
  void setButtonStop();
  void setButtonReset();
  void setDetection();
  void setDetectionNear();
  void setDeepSleep();

  void setSector(int s);
  int getSector();

  bool isInIdle();  
  bool isButtonStartPressed();
  bool isButtonStopPressed();
  bool isButtonResetPressed();
  bool isDetectionNear();
  bool isDetection();
  bool isInDeepSleep();
  
  void reset();
  void resetDetections();

private:

  bool idle;
  bool buttonStart;
  bool buttonStop;
  bool buttonReset;
  bool detectionNear;
  bool detection;
  bool sleep;

  int sector;

};

#endif
