#include "Context.h"

Context::Context() {
  idle = false;
  buttonStart = false;
  buttonStop = false;
  buttonReset = false;
  detectionNear = false;
  detection = false;
}

bool Context::isInIdle() {
  return idle;
}

bool Context::isButtonStartPressed() {
  return buttonStart;
}

bool Context::isButtonStopPressed() {
  return buttonStop;
}

bool Context::isButtonResetPressed() {
  return buttonReset;
}

bool Context::isDetectionNear() {
  return detectionNear;
}

bool Context::isDetection() {
  return detection;
}

int Context::getSector() {
  return this->sector;
}

bool Context::isInDeepSleep() {
  return sleep;
}

void Context::setInIdle() {
  this->reset();
  idle = true;
}

void Context::setButtonStart() {
  this->reset();
  buttonStart = true;
}

void Context::setButtonStop() {
  this->reset();
  buttonStop = true;
}

void Context::setButtonReset() {
  this->reset();
  buttonReset = true;
}

void Context::setDetection() {
  this->reset();
  detection = true;
}

void Context::setDetectionNear() {
  this->reset();
  detectionNear = true;
}

void Context::setSector(int s) {
  sector = s;
}

void Context::setDeepSleep() {
  this->sleep = true;
}

void Context::reset() {
  idle = false;
  buttonStart = false;
  buttonStop = false;
  buttonReset = false;
  detectionNear = false;
  detection = false;
  sleep = false;
}

void Context::resetDetections() {
  detectionNear = false;
  detection = false;
}

