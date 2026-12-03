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

  void setSector(int s);
  int getSector();

  bool isInIdle();  
  bool isButtonStartPressed();
  bool isButtonStopPressed();
  bool isButtonResetPressed();
  bool isDetectionNear();
  bool isDetection();
  
  void reset();
  void resetDetections();

private:



  bool idle;
  bool buttonStart;
  bool buttonStop;
  bool buttonReset;
  bool detectionNear;
  bool detection;

  int sector;

};

#endif
