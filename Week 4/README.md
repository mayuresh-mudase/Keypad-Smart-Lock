# ESP32 Keypad Smart Lock – Week 4

## Project Overview
This project implements an ESP32-based password-protected smart lock using an ESP32 DevKit V1, 4×4 keypad, I2C LCD, SG90 servo motor, LEDs and buzzer.

## Week 4 Objectives
- Test the implemented smart lock features using Wokwi.
- Record the results of 10 test scenarios.
- Identify and fix any issues found during testing.
- Document the project and record a demonstration video.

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

## Testing
The project is tested using the 10 scenarios listed in [`test-checklist.md`](test-checklist.md).

Update the checklist with the actual result of each test. Mark a scenario as **PASS** only after verifying its expected result in the simulation.

## Simulation
- Platform: Wokwi
- Project URL: Add your Wokwi project URL here.

## Demonstration
Record a short screen demonstration showing:
1. The complete circuit.
2. Successful PIN authentication and unlocking.
3. Automatic locking after 10 seconds.
4. Lockout after three incorrect PIN attempts.
5. PIN change using the old PIN.
6. Restarting the simulation and testing the updated PIN.

Demo video: Add your video link here.

## Learning Outcomes
Through this project, I practised embedded-system testing and debugging, PIN-based authentication, finite state machine implementation, non-blocking timing with `millis()`, and persistent data storage using ESP32 Preferences.

## Note
This project is currently being validated in Wokwi simulation. Simulation persistence behaviour may differ from actual ESP32 hardware flash-storage behaviour.
