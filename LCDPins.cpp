#include "LCDPins.h"

LCDPins::LCDPins()
{

}


LCDPins::LCDPins(uint8_t RS, uint8_t RW, uint8_t ENABLE, uint8_t DATA1, uint8_t DATA2, uint8_t DATA3, uint8_t DATA4)
{
  this->RS = RS;
  this->RW = RW;
  this->ENABLE = ENABLE;
  this->DATA1 = DATA1;
  this->DATA2 = DATA2;
  this->DATA3 = DATA3;
  this->DATA4 = DATA4;
}