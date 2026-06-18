#include <Arduino.h>
#include "Retracter.h"
#include "SensorFeedback.h"
#include "LCDManager.h"
#include "LCDPins.h"

// SETTINGS HERE   ============
#define USING_STATIC_TIMINGS //keep uncommented if you want to ignore beambreaks or if they are not installed
#define TIMEOUT_MARGIN_MULTIPLY 1.5
// END OF SETTINGS ============


// SMART_WAIT(pin, timeoutMillisecond)
// Abstracted timing macro for sensor-aware delays
// If USING_STATIC_TIMINGS is defined:
//    → Executes a fixed delay (ignores sensor input)
//    → Use for deterministic timing
// If USING_STATIC_TIMINGS is not defined:
//    → Waits for sensor signal using waitForSensorWithFailsafe()
//    → Ideal for waiting until something is either complete (or detecting if there's a failure)
//    → Timeout is scaled (×1.5) to allow for signal latency or mechanical variance
#ifdef USING_STATIC_TIMINGS
  #define SMART_WAIT(pin, timeoutMillisecond) delay(timeoutMillisecond)
#else
  #define SMART_WAIT(pin, timeoutMillisecond) sensorManager.smartWaitWrapper(TIMEOUT_MARGIN_MULTIPLY, pin, (int)(timeoutMillisecond*TIMEOUT_MARGIN_MULTIPLY))
#endif

/*
  Written by Makayla Burgin, originally by Matthew Warmington
  Script to run the autosaw. This program is therefore called AUTOSAW (version 1)
  2026
*/

// If the LCD is blank or unresponsive:
// 1. Verify power supply to the screen (check VCC/GND).
// 2. Inspect connector for looseness or bent pins.
// 3. Confirm initialization code is running (e.g., lcd.begin()).

//start constants =====================================
//rs, rw, enable, D1 - D4 || Width, Height (of device)
// P, Bl, G, Y, O, R, Br

LCDPins lcdPins = LCDPins(10, 9, 8, A0, A1, A2, A3);
LCDManager LCDMgr = LCDManager(lcdPins, 16, 2);
constexpr uint8_t STOCK = 3;      //Activates piston to compact wood into cartridge
constexpr uint8_t CLAMP = 7;      //Pneumatic clamp to secure wood during cutting
constexpr uint8_t STOPPERS5 = 4;  //First stopper (CYL3), first to engage, allows for first cut
constexpr uint8_t STOPPERS4 = 5;  //Second stopper (CYL2), second to engage, allows for second cut, retracts for third
constexpr uint8_t EXTENDER = 6;   //Manual trigger to initiate full cut cycle

constexpr uint8_t LENGTH_WISE_ARDUINOSIDE_BEAMBREAK = 11;
constexpr uint8_t LENGTH_WISE_OPERATORSIDE_BEAMBREAK = 12;
constexpr uint8_t STOCK_BEAMBREAK = 13;
constexpr uint8_t CYCLEBUTTON = 2;

constexpr int REPOSITION_WAIT = 2000;
constexpr int CLAMP_WAIT = 3000;
constexpr int TRAVERSE_WAIT = 3000;
//end constants =====================================

enum class procedureState : uint8_t
{
  mainProc,
  diffProc,
  rearProc,
  idling
};
procedureState currentProc = procedureState::idling;

const int pistonPins[] = {STOCK, CLAMP, STOPPERS5, STOPPERS4, EXTENDER}; //CHANGE THIS if you add more pistons or actuators
Retracter retractControl(pistonPins, sizeof(pistonPins) / sizeof(pistonPins[0]));
SensorFeedback sensorManager;


// Waits until the specified pin reads LOW (i.e., button pressed).
// Assumes the pin is configured with INPUT_PULLUP and the button is wired to GND.
// WARNING: This loop blocks indefinitely until the pin goes LOW—use with caution in time-sensitive code
void yieldWhenHigh(byte pin = CYCLEBUTTON)
{
  while (true)
  {
    while (digitalRead(pin) == HIGH) // Waiting for active-low button press
    {
      delay(10); // Polling delay to reduce microcontroller usage
    }
    delay(20);
    if (digitalRead(pin) == HIGH) continue; //debounce
    break; //if no bounce, break
  }
}


void setup() 
{  
  //Initial setup
  for (uint8_t i = 0; i <= 10; i++) 
  {
    if(i != CYCLEBUTTON)
    {
      pinMode(i, OUTPUT);  //init all pins
    }
    else
    {
      pinMode(i, INPUT_PULLUP);
    }
  }
  
  
  LCDMgr.runtimeSetup();
  LCDMgr.splashScreen();


  byte stage = 0;
  const int STEPS = 5;
  const int MILLI_PER_STEP = 3000;
  //=====PRETEST=====
  //allows us to poll for a skip request
  //Divided by 10 to not hammer the microcontroller
  LCDMgr.printTwoLines("PRETEST - START", "HANDS OFF !!!");
  delay(3000);
  LCDMgr.clear();
  LCDMgr.clearAndPrintLine("PRETEST - MOVING", 0);
  for(unsigned int count = 0; count < (STEPS * MILLI_PER_STEP) / 10; count++)
  {
    if (digitalRead(CYCLEBUTTON) == LOW) break; //User can press CYCLE to skip pretest
    
    if(count*10 < MILLI_PER_STEP && stage == 0)
    {
      LCDMgr.clearAndPrintLine("CYL 5 EXTEND", 1);
      retractControl.retractAllExcept(STOCK);
      retractControl.insert(STOCK);
      stage = 1;
    }
    else if (count*10 >= MILLI_PER_STEP && count *10 < MILLI_PER_STEP * 2 && stage == 1)
    {
      LCDMgr.clearAndPrintLine("CYL 4 EXTEND", 1);
      retractControl.retractAllExcept(CLAMP);
      retractControl.insert(CLAMP); 
      stage = 2;
    }
    else if (count*10 >= MILLI_PER_STEP * 2 && count *10 < MILLI_PER_STEP * 3 && stage == 2)
    {   
      LCDMgr.clearAndPrintLine("CYL 3 RETRACT", 1);
      retractControl.retractAllExcept(STOPPERS5);
      retractControl.insert(STOPPERS5); 
      stage = 3;
    }
    else if (count*10 >= MILLI_PER_STEP * 3 && count *10 < MILLI_PER_STEP * 4 && stage == 3)
    {
      LCDMgr.clearAndPrintLine("CYL 2 RETRACT", 1);
      retractControl.retractAllExcept(STOPPERS4);
      retractControl.insert(STOPPERS4);
      stage = 4;
    }
    else if (count * 10 >= MILLI_PER_STEP * 4 && count * 10 < MILLI_PER_STEP * 5 && stage == 4)
    {
      LCDMgr.clearAndPrintLine("CYL 1 EXTEND", 1);
      retractControl.retractAllExcept(EXTENDER);
      retractControl.insert(EXTENDER);
      stage = 5;
    }
    delay(10);
  }
 
  //Get everything into starting config, ready to take a wood block
  delay(1000);
  LCDMgr.printTwoLines("PRETEST OVER", "RESETTING");
  retractControl.resetCylinders();
  delay(2000);
}


// Prepares the machine for a procedure by clamping the part and prompting the user.
// Displays procedure number and waits for user to initiate via button press.
void preProcedure(const char* procedure)
{
  LCDMgr.clearAndPrintLine("RESETTING", 1);
  retractControl.resetCylinders();
  delay(2000);

  LCDMgr.printTwoLines("INSERT PART", "& CYCLE TO CLAMP");
  yieldWhenHigh();

  LCDMgr.printTwoLines(procedure, "CLAMPING");

  retractControl.retract(CLAMP); //Ensures clamp is open
  retractControl.insert(STOCK);

  SMART_WAIT(STOCK_BEAMBREAK, REPOSITION_WAIT);

  retractControl.insert(CLAMP);

  SMART_WAIT(255, CLAMP_WAIT);

  LCDMgr.printTwoLines(procedure, "CYCLE TO START");
  yieldWhenHigh();
}


// Executes a full cutting pass sequence:
// - Repositions wood (STOCK piston)
// - Secures with clamp (CLAMP piston)
// - Extends blade (EXTENDER actuator)
// Timing is controlled via rWait, cWait, and eWait (in milliseconds).
// If firstPass is true, skips initial reposition/clamp to avoid redundant motion.
void makePass(int rWaitMilliseconds, int cWaitMilliseconds, int tWaitMilliseconds, uint8_t passNo, bool firstPass)
{
  char prefix[8];
  snprintf(prefix, sizeof(prefix), "%d", passNo); //cursed 1970's code
  if(!firstPass)
  {
    //re-compress it and clamp down
    const char* message = "a/ INDEXING";
    char* statusMessage = LCDMgr.concat(prefix, message);

    LCDMgr.clearAndPrintLine(statusMessage, 1);
    retractControl.insert(STOCK);
    SMART_WAIT(STOCK_BEAMBREAK, rWaitMilliseconds);
    retractControl.insert(CLAMP);
    SMART_WAIT(255, cWaitMilliseconds);
    //retractControl.retract(STOCK); //removed due to matthew's concerns of stability
  }

  const char* message = "b/ CUTTING";
  char* statusMessage = LCDMgr.concat(prefix, message);
  LCDMgr.clearAndPrintLine((const char*) statusMessage, 1);
  retractControl.insert(EXTENDER);
  SMART_WAIT(LENGTH_WISE_ARDUINOSIDE_BEAMBREAK, tWaitMilliseconds);
  retractControl.retract(EXTENDER);
  SMART_WAIT(LENGTH_WISE_OPERATORSIDE_BEAMBREAK, tWaitMilliseconds);
  retractControl.retract(CLAMP);
  retractControl.retract(STOCK);
}


// Convenience wrapper for makePass():
// Uses default timing constants (REPOSITION_WAIT, CLAMP_WAIT, TRANSVERSE_WAIT)
// Automatically sets firstPass = true for passNo == 1
inline void makePass(byte passNo)
{
  makePass(REPOSITION_WAIT, CLAMP_WAIT, TRAVERSE_WAIT, passNo, passNo == 1);
}


void completeProcedure(const char* procName)
{
  LCDMgr.printTwoLines(procName, "REMOVE PART NOW");
  retractControl.insert(STOPPERS5);
  retractControl.insert(STOPPERS4);
  retractControl.retract(CLAMP);
  retractControl.retract(STOCK);
  yieldWhenHigh();
}


// Executes the main procedure consisting of three cutting passes on the primary side.
void mainProcedure() { 
  preProcedure("1 MAIN CUT");
  makePass(1);

  retractControl.insert(STOPPERS5);
  SMART_WAIT(255, REPOSITION_WAIT);
  
  makePass(2);

  retractControl.insert(STOPPERS4);
  SMART_WAIT(255, REPOSITION_WAIT);

  makePass(3);

  completeProcedure("1 MAIN CUT");
}


// Executes the upside-down procedure with a single cutting pass.
void diffCutProcedure()
{
  preProcedure("2 DIFF CUT"); 
  makePass(1); 
  completeProcedure("DIFF"); 
}


void rearWingProcedure()
{
  //NOTICE: do NOT extend STOCK at ANY point unless you warn the user to retract both stops
  //doing so may cause mechanical damage
  LCDMgr.clearAndPrintLine("RESETTING", 1);
  retractControl.resetCylinders();
  delay(2000);

  
  //cut 1
  LCDMgr.printTwoLines("EXTEND STOP 1", "THEN PRESS CYCLE");
  yieldWhenHigh();
  LCDMgr.printTwoLines("PLACE PART UDOWN", "& CYCLE TO CLAMP");
  yieldWhenHigh();
  retractControl.insert(CLAMP);
  SMART_WAIT(255, CLAMP_WAIT);
  LCDMgr.printTwoLines("3a REAR READY", "CYCLE TO START");
  yieldWhenHigh();
  retractControl.insert(EXTENDER);
  SMART_WAIT(LENGTH_WISE_ARDUINOSIDE_BEAMBREAK, TRAVERSE_WAIT);
  retractControl.retract(EXTENDER);
  SMART_WAIT(LENGTH_WISE_OPERATORSIDE_BEAMBREAK, TRAVERSE_WAIT);

  //cut 2
  LCDMgr.printTwoLines("EXTEND STOP 2", "THEN PRESS CYCLE");
  yieldWhenHigh();
  LCDMgr.printTwoLines("PLACE PART UDOWN", "& CYCLE TO CLAMP");
  yieldWhenHigh();
  retractControl.insert(CLAMP);
  SMART_WAIT(255, CLAMP_WAIT);
  LCDMgr.printTwoLines("3b REAR READY", "CYCLE TO START");
  yieldWhenHigh();
  retractControl.insert(EXTENDER);
  SMART_WAIT(LENGTH_WISE_ARDUINOSIDE_BEAMBREAK, TRAVERSE_WAIT);
  retractControl.retract(EXTENDER);
  SMART_WAIT(LENGTH_WISE_OPERATORSIDE_BEAMBREAK, TRAVERSE_WAIT);
  
  completeProcedure("REAR");
  retractControl.resetCylinders(); //CAUTION: this will extend both pnumatic stoppers, pinch risk
  LCDMgr.printTwoLines("RETRACT BOTH STOPS", "THEN PRESS CYCLE");
  yieldWhenHigh();
}


// Main loop alternates between main and upside-down procedures.
// Displays readiness messages and waits for user to initiate each cycle.
// I refactored your code matthew lmao gottem
void loop() 
{ 
  delay(500); //otherwise the button stays HIGH.
  retractControl.resetCylinders();
  LCDMgr.clear();
  if(currentProc == procedureState::mainProc)
  {
    LCDMgr.printTwoLines("1 MAIN CUT", "PRESS TO PROCEED");
    yieldWhenHigh();
    mainProcedure();
    currentProc = procedureState::diffProc;
  } 
  else if (currentProc == procedureState::diffProc)
  {
    LCDMgr.printTwoLines("2 DIFF CUT", "PRESS TO PROCEED");
    yieldWhenHigh();
    diffCutProcedure();
    currentProc = procedureState::rearProc;
  }
  else if (currentProc == procedureState::rearProc)
  {
    LCDMgr.printTwoLines("3 BACK CUT", "PRESS TO PROCEED");
    yieldWhenHigh();
    rearWingProcedure();
    currentProc = procedureState::idling;
  }
  else
  {
    //code to run while idling
    LCDMgr.printTwoLines("AUTOSAW IDLING", "P. CYCLE TO PROCEED");
    yieldWhenHigh();
    currentProc = procedureState::mainProc;
  }
}
