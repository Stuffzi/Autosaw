# 1. Introduction
## a. Title
AutoSaw: An automated table saw, built as a student project on the Arduino platform.

## b. Purpose
The AutoSaw is an automated table saw with the purpose of creating 1" (or wider) notches on a rectangular piece of pre-cut wood. These cuts are on the fuselage of a wooden plane (not airworthy), which is meant for childrens' toys for charitable use. These cuts allow for the slotting and gluing of the "wing", the "horizontal stabilizer", and the wheel base. The AutoSaw is meant to do this in vast numbers without fatiguing the operator.

## c. Safety
- The AutoSaw is a dangerous device and should only be used under the supervison of an instructor.
- The AutoSaw is extremely loud; operators must wear hearing protection.
- The AutoSaw contains 120VAC wiring and must be de-energized before internal maintinance.
- Disconnect power, engage the E-Stop, and switch off the device before working on the motor, belt, or blade.
- Depressurize the pneumatic system before working on the pnumatic parts.
- Pinch risk: Do not place your fingers in the line of any piston while the device is pressurized.
- Do not block, force, or manually move any piston or the carriage while the system is energized or pressurized.
- Press the E‑Stop immediately if the machine behaves or sounds abnormal (e.g., loud clanging).
- Press E-Stop immediately if the motor fails to start.
- Do not place anything except for wood in the carriage.
- Retract Stop 1 and Stop 2 when prompted; failure to do so may damage the machine.


# 2. Description
## a. Summary of what must be done
1. A 3" cut must be made at the top, using a 1" blade. This requires three passes, and the part moving laterally
2. A 1" cut is then made on the reverse side, after rotating the part on the lengthwise axis. This is straightforward as only one cut must be made
3. A 2" Cut is made. This cut requires precise positioning, which is why Stop 1 and Stop 2 exist.
The operator performs the following sequence when prompted:
(a) Rotate the blank so the 3" cut faces downward.
(b) Rotate the blank end‑for‑end (the right end becomes the left).
(c) Extend Stop 1, press the blank against it, and run a cycle.
(d) Retract Stop 1, extend Stop 2, press the blank against it, and run another cycle.
(e) Retract both stops.
4. The part is finished.

## b. I/O
- The AutoSaw uses 120VAC 1P 60hz.
- The control system is provided 24VDC by an integrated power supply box.
- The pnumatic system must be connected to 100-120psig general service air in operation.
- Note that the pneumatic system should be disconnected when not in use, as it tends to leak air
- Input: Blank wooden rectangular prism
- Output: Cut wooden wooden fuselage toy

## c. Components
The AutoSaw consists of:
### c1: Mechanical
1. The TABLESAW itself. The motor is always running if power is supplied AND switched on AND there is no manual E-Stop. The control computer does not dictate motor power
2. Stop 1: A MANUAL stopper, comprised of a tiny flick-piston, which the operator must retract and extend when prompted to. Only used on the 3rd procedure [HUMAN CONTROLLED]
3. Stop 2: Same as above, except it's a massive bolt that can be toggled downard. These two stops are manual because I ran out of solenoids [HUMAN CONTROLLED]
4. BLANK: A wooden rectangular prism which is destined for the finished toy. Part that is cut.
5. CARRIAGE: A sturdy aluminum block that allows the BLANK to travel horizontally relative to the saw, so that multiple cuts can be made.

### c2: Electrical
6. Arduino UNO-derivitive (1)
7. CYCLE button (pin 2), connects to the UNO directly, simply a push button. This sets a pin LOW when the operator wants to prompt an action (the autosaw idles otherwise)
8. E-Stop button. This is not connected to the UNO per-se, but it cuts power to the entire device, including the UNO.
9. LCD: A 16x2 lcd screen for operator use. Essential because the operator must follow prompts.

### c3: Pistons
10. EXTENDER (pin 6): A very long (~14") piston which moves the entire CARRIAGE across the TABLESAW to and from the OPERATOR. [UNO CONTROLLED]
11. CLAMP (pin 7): Two small pneumatic clamps that hold down the BLANK while in a cutting operation. [UNO CONTROLLED]
12. STOPPERS4 / STOPPERS5 (pins 5, 4, not a typo): Two Arduino‑controlled positioning stops spaced 1" apart. When the STOCK piston presses the BLANK downward, these stops determine how far the BLANK can shift laterally, enabling 1", 2", or 3" cut widths depending on which stops are raised. [UNO CONTROLLED]
13. STOCK (pin 3): A long pneumatic piston which presses down on the BLANK, pressing it on the STOPPERS5 and STOPPERS4 to position it for a cut. [UNO CONTROLLED]

# 3. Operation
## a. Before cutting
1. Verify the machine is in a safe state: E‑Stop pressed, air supply disconnected, and power unplugged or switched off.
2. Manually rotate the blade and belt to confirm they move freely and that all pulleys are secure.
3. Slide the carriage through its full travel and verify that Stop 1 and Stop 2 extend and retract without binding. Inspect for loose or bent components.
4. Connect 120PSIG to the air hose. Connect 120VAC 1p to the machine plug.
5. Release the E‑Stop by twisting it clockwise. Turn on the general power switch.
6. CAUTION: The saw will now begin rotating. It is loud and it will vibrate during its normal startup. Wear hearing protection and keep clear of the saw.
7. Allow the saw to reach steady operating speed (audible stabilization).
8. Turn on the control‑power switch and wait for the LCD prompt before continuing.

## b. First cut
** CAUTION: Ensure that Stop 1 and Stop 2 are fully retracted. Otherwise, STOCK will collide with either Stop 1 or Stop 2, damaging the stops. **
9. Press CYCLE until prompted by the LCD to "INSERT PART".
10. Insert the BLANK into the CARRIAGE, press CYCLE to CLAMP when ready.
11. CAUTION: The pneumatic STOCK and CLAMP(s) will now engage. Keep fingers clear of the BLANK area.
12. When prompted by the LCD, press CYCLE to begin the operation.
13. Wait until the LCD prompts: "REMOVE PART NOW"
14. Remove the finished part.
15. WARNING: Pressing CYCLE will extend both STOPPERs which move rapidly and with force. Keep your hands completely free of this area.
16. Press CYCLE to reset both STOPPERS.

## c. Second cut
17. Press cycle until prompted by the LCD to "INSERT PART".
18. Insert the BLANK into the CARRIAGE __upside down__, press CYCLE to CLAMP when ready.
19. When prompted by the LCD< press CYCLE to begin the operation.
20. Wait until the LCD prompts: "REMOVE PART NOW"
21. Remove the finished part
22. Press CYCLE to reset both STOPPERS

## d. Third cut
23. Press CYCLE until prompted by the LCD to "EXTEND STOP 1"
24. Extend Stop 1 and press CYCLE.
25. Insert the BLANK into the CARRIAGE with the 3" cut facing down
26. Rotate the right end to now be the left end.
27. __Manually apply__ pressure against the BLANK, keeping it firm against Stop 1.
28. WARNING: Keep your fingers clear of the clamping area.
30. Press CYCLE to engage the clamps
31. Remove your hands from the CARRIAGE immediately after clamping
32. WARNING: Keep your hands off the BLANK as it traverses through the machine
33. Press CYCLE to run a cutting operation.
34. When prompted, __retract__ Stop 1 and __extend__ Stop 2.
35. WARNING: Failing to retract Stop 1 may cause mechanical damage.
36. Press CYCLE
27. __Manually apply__ pressure against the BLANK, keeping it firm against Stop 2.
28. WARNING: Keep your fingers clear of the clamping area.
30. Press CYCLE to engage the clamps
38. When prompted, __retract__ both stops and press CYCLE.
39. Remove the part. The part is now complete.

## e. Normal shut down
40. Wait until the saw is idling.
41. Turn off control power
42. Wait until the LCD turns off.
43. Turn off main power.
44. Engage the E-Stop if undergoing maintinance.
45. Disconnect power if undergoing maintinance.
46. De-pressurize the system by disconnecting the pneumatic hose.
47. Coil the cord neatly.
48. Sweep off wood dust from the saw once all motion has stopped.

## f. Emergency shut down
40. Press the E-Stop immediately if safe to reach.
41. Otherwise, manually disconnect power by:
42a. Tripping the breaker
42b. Pulling the plug
43. Depressurize the system by disconnecting the hose, or at the valve.
44. Remove debris and BLANK if necessary.
45. Contact instructor.


# 4. Further improvement
The code is set up so that the timing delays may be modified as necessary. I have also included a config to set up three beambreak sensors as a alternative for timing. I was not able to set up these beambreaks before graduating, but further maintainers may find it worthwhile to add these.

A current issue is that if the operator leaves either stop extended when they should not have, mechanical damage may follow. I was not able to add interlocks before graduation.

In terms of physical improvements, an acrylic box to replace the old, structurally weak wooden box was planned. I was not able to get this constructed before graduation. The files may be located in this repository. These are .DXF for laser cutting out of 1/8" acrylic



Created by Makayla B, 2026. MIT license. Originally maintained by Matthew W. 
