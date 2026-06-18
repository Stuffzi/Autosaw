#include "Retracter.h"
#include <Arduino.h>
const int DELAY = 300; //arbitrary value set by matthew, ask him?


Retracter::Retracter(const int* pistonPins, int count)
{
  this->pistonPins = pistonPins;
  numPistonCount = count;
}


//Makes a solenoid (electrically) closed, extending the cylinder
void Retracter::insert(int port)
{
  digitalWrite(port, HIGH);
}


//Makes a solenoid (electrically) open, retracting the cylinder
void Retracter::retract(int port)
{
  digitalWrite(port, LOW);
}


void Retracter::retractAllExcept(int port)
{
  for(int i = 0; i < numPistonCount; i++)
  {
    int pin = pistonPins[i];
    if(pin != port)
    {
      retract(pin);
    }
  }
}


//Retracts all cylinders, making everything "reset", superior for preparing a cycle
void Retracter::resetCylinders()
{
  for(int i = 0; i < numPistonCount; i++)
  {
    retract(pistonPins[i]);
  }
}
