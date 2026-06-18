#include "LCDManager.h"
#include <Arduino.h>
#include <string.h>

// If the LCD is blank or unresponsive:
// 1. Verify power supply to the screen (check VCC/GND).
// 2. Inspect connector for looseness or bent pins.
// 3. Confirm initialization code is running (e.g., lcd.begin()).


// Clears only the specified line and prints the given text.
// Useful for updating a single line without affecting the rest of the display.
void LCDManager::clearAndPrintLine(const char* text, uint8_t line)
{
  lcd.setCursor(0, line);
  for(byte i = 0; i<width; i++) lcd.print(" "); //clears line
  lcd.setCursor(0, line);
  lcd.print(text);
}


// Clears the entire LCD and prints the given text on the first line.
// This is necessary to ensure consistent display output across devices.
void LCDManager::clearAllAndPrint(const char* text)
{
  clear();
  lcd.setCursor(0, 0);
  lcd.print(text);
}


//Clears entire device and prints text on line 1 and text2 on line 2
void LCDManager::printTwoLines(const char* text, const char* text2)
{
  clear();
  lcd.setCursor(0, 0);
  lcd.print(text);
  lcd.setCursor(0, 1);
  lcd.print(text2);
}


//Clears entire device
void LCDManager::clear()
{
  lcd.clear();
}


void LCDManager::splashScreen()
{
  printTwoLines("AUTOSAW V1.2", "LWHS CTE");
  delay(3000);
  clear();
}


void LCDManager::runtimeSetup()
{
  lcd.begin(width, height);
}


//yes I know this is 'bad code'. It's arduino
const char* LCDManager::concat(const char* str1, const char* str2)
{
  snprintf(concatSpace, 17, "%s%s", str1, str2);

  return concatSpace;
}


LCDManager::LCDManager(const LCDPins& pins, uint8_t w, uint8_t h) 
  : width(w), height(h), lcd(pins.RS, pins.RW, pins.ENABLE, pins.DATA1, pins.DATA2, pins.DATA3, pins.DATA4)
{
  
}
