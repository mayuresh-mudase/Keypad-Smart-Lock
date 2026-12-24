# ESP32 Keypad Smart Lock – Week 4

## Project Overview
This project implements an ESP32-based password-protected smart lock using an ESP32 DevKit V1, 4×4 keypad, I2C LCD, SG90 servo motor, LEDs and buzzer.

## Week 4 Objectives
- Test the implemented smart lock features using Wokwi.
- Run and verify 10 test scenarios.
- Check the system's authentication, timing, lockout and PIN-management behaviour.
- Document the project and prepare a demonstration recording.

## Implemented Features
- PIN-based authentication.
- Automatic locking after 10 seconds.
- 30-second lockout after three incorrect PIN attempts.
- PIN change after verification of the existing PIN.
- PIN storage using the ESP32 Preferences library (NVS).

## Hardware Components
- ESP32 DevKit V1
- 4×4 matrix keypad
- 16×2 I2C LCD
- SG90 servo motor
- Active buzzer
- Red LED and green LED
- 220Ω resistors

## Software and Tools
- Arduino C++
- Wokwi Simulator
- Keypad library
- LiquidCrystal I2C library
- ESP32Servo library
- ESP32 Preferences (NVS)

## Testing and Verification
All 10 scenarios in [`test-checklist.md`](test-checklist.md) were executed and verified successfully in the Wokwi simulation.

The tests covered:
1. Correct PIN authentication and unlocking.
2. Rejection of an incorrect PIN.
3. Lockout after three consecutive incorrect PIN attempts.
4. Rejection of authentication attempts during lockout.
5. Return to normal operation after the 30-second lockout.
6. Automatic relocking after 10 seconds.
7. Clearing entered PIN digits using `*`.
8. Verification of the existing PIN before changing it.
9. Saving a new PIN after confirmation.
10. Restarting the simulation and checking the saved PIN.

**Test result: 10/10 scenarios passed in simulation.**

## Simulation
- Platform: Wokwi
- Project URL: https://wokwi.com/projects/484272158639607809

## Demonstration
Record a short screen demonstration showing:
1. The complete circuit.
2. Successful PIN authentication and unlocking.
3. Automatic locking after 10 seconds.
4. Lockout after three incorrect PIN attempts.
5. PIN change using the old PIN.
6. Restarting the simulation and testing the updated PIN.

Demo video: https://youtu.be/EMrCHIYN3qo

## Learning Outcomes
Through this project, I practised systematic embedded-system testing and verification, debugging, PIN-based authentication, finite state machine implementation, non-blocking timing with `millis()`, and persistent data storage using ESP32 Preferences. I also learned how to document test coverage and communicate project results clearly.

## Note
The features were tested in Wokwi simulation. Persistence results in simulation may differ from actual ESP32 hardware flash-storage behaviour; physical power-cycle testing is separate.
