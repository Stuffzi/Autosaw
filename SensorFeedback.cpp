#include "SensorFeedback.h"

inline int SensorFeedback::findSingleDigitNumber(int num)
{
  while (num > 10)
  {
    num /= 10;
  }
  return num;
}


// Waits for a sensor on [pin] to match [mode] (e.g., HIGH or LOW).
// Returns true immediately if the signal is detected.
// If [timeoutMillisecond] is -1, waits indefinitely (use with caution).
// Otherwise, polls until timeout expires, then returns false.
bool SensorFeedback::waitForSensorWithFailsafe(byte pin, int timeoutMillisecond, byte lookFor)
{
  int holdingPeriod = findSingleDigitNumber(timeoutMillisecond); // Polling interval (≤10ms recommended)
  int holdingTime = 0;

  while(holdingTime + holdingPeriod < timeoutMillisecond || timeoutMillisecond == -1)
  {
    if (digitalRead(pin) == lookFor) return true;
    if (timeoutMillisecond != -1) holdingTime += holdingPeriod;
    delay(holdingPeriod);
  }

  return false; //Implies timing failure or jam or mechanical failure. Abort procedure and trigger soft-emergency stop.
}


//Waits for a LOW signal from a beambreak on [pin], then returns
//If the signal does not appear by the indicated timeout, then it returns false (if not -1)
inline bool SensorFeedback::waitForSensorWithFailsafe(byte pin, int timeoutMillisecond)
{
  return waitForSensorWithFailsafe(pin, timeoutMillisecond, LOW);
}


bool SensorFeedback::smartWaitWrapper(float timeoutMultiplier, byte pin, int timeoutMillisecond, byte lookFor)
{
  if (pin != 255)
  {
    return waitForSensorWithFailsafe(pin, timeoutMillisecond, lookFor);
  }
  else
  {
    delay((int) timeoutMillisecond/timeoutMultiplier);
    return true;
  }
}


bool SensorFeedback::smartWaitWrapper(float timeoutMultiplier, byte pin, int timeoutMillisecond)
{
  if (pin != 255)
  {
    return waitForSensorWithFailsafe(pin, timeoutMillisecond);
  }
  else
  {
    delay((int) timeoutMillisecond/timeoutMultiplier);
    return true;
  }
}


SensorFeedback::SensorFeedback()
{
  
}