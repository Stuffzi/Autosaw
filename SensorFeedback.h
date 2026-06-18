#pragma once
#include <Arduino.h>

class SensorFeedback
{
  private:
    inline int findSingleDigitNumber(int num);
    
  public:
    bool waitForSensorWithFailsafe(byte pin, int timeoutMillisecond, byte lookFor);
    inline bool waitForSensorWithFailsafe(byte pin, int timeoutMillisecond);
    bool smartWaitWrapper(float timeoutMultiplier, byte pin, int timeoutMillisecond, byte lookFor);
    bool smartWaitWrapper(float timeoutMultiplier, byte pin, int timeoutMillisecond);
    
    SensorFeedback();
};