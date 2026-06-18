#pragma once
#include <stdint.h>

class LCDPins
{
public:
  uint8_t RS = 0;
  uint8_t RW = 0;
  uint8_t ENABLE = 0;
  uint8_t DATA1 = 0;
  uint8_t DATA2 = 0;
  uint8_t DATA3 = 0;
  uint8_t DATA4 = 0;

  LCDPins();
  LCDPins(uint8_t RS, uint8_t RW, uint8_t ENABLE, uint8_t DATA1, uint8_t DATA2, uint8_t DATA3, uint8_t DATA4);
};
