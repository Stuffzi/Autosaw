#pragma once
#include "LCDPins.h"
#include <LiquidCrystal.h>

class LCDManager
{
  private:
    LiquidCrystal lcd;
    uint8_t width;
    uint8_t height;
    char concatSpace[17];

  public:
  
    void clearAndPrintLine(const char* text, uint8_t line);
    void clearAllAndPrint(const char* text);
    void printTwoLines(const char* text, const char* text2);
    void clear();
    void splashScreen();
    void runtimeSetup();
    const char* concat(const char* str1, const char* str2);
    LCDManager(const LCDPins& pins, uint8_t width, uint8_t height);
};
