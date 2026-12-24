# Week 4 – Smart Lock Test Checklist

**Project:** ESP32 Keypad Smart Lock  
**Platform:** Wokwi Simulator  
**Test result:** All 10 scenarios completed successfully.

## Test Scenarios

| No. | Test scenario | Expected result | Actual result / observations | Status |
|---:|---|---|---|---|
| 1 | Enter the correct PIN and press `#`. | The lock unlocks, the servo moves to the unlock position, and the green LED indicates access granted. | Correct PIN was accepted and the lock unlocked as expected. | PASS |
| 2 | Enter an incorrect PIN and press `#`. | Access is denied and the system remains locked. The failure indication is shown. | Incorrect PIN was rejected and the lock remained locked. | PASS |
| 3 | Enter three consecutive incorrect PINs. | The system enters lockout for 30 seconds. | The system entered the 30-second lockout after three incorrect attempts. | PASS |
| 4 | Attempt PIN authentication during the lockout period. | Authentication is rejected or ignored while lockout is active. | PIN authentication was not accepted during the lockout period. | PASS |
| 5 | Wait until the 30-second lockout expires. | The system exits lockout and allows PIN entry again. | The lockout ended after the waiting period and PIN entry was available again. | PASS |
| 6 | Unlock the system and wait 10 seconds without further input. | The servo returns to the locked position automatically. | The lock automatically returned to the locked position after 10 seconds. | PASS |
| 7 | Start entering a PIN and press `*`. | The entered PIN is cleared. | Pressing `*` cleared the entered PIN. | PASS |
| 8 | Press `A` and enter the correct existing PIN. | The system accepts the old PIN and prompts for a new PIN. | The existing PIN was verified and the system prompted for a new PIN. | PASS |
| 9 | Enter a new PIN and enter it again for confirmation. | If both entries match, the system saves the new PIN and displays a success message. | The matching new PIN was accepted and the system displayed the update confirmation. | PASS |
| 10 | Restart the Wokwi simulation and enter the new PIN. | Verify whether the new PIN is retained and accepted after restart. | The updated PIN was retained and accepted after restarting the Wokwi simulation. | PASS |

## Test Summary

- Total scenarios: 10
- Passed: 10
- Failed: 0
- Not tested: 0

**Overall result: 10/10 test scenarios passed in Wokwi simulation.**

## Issues Found
No issues were reported during the completed test scenarios.

## Notes
- All results above refer to testing performed in Wokwi simulation.
- Simulation persistence behaviour may differ from actual ESP32 hardware NVS behaviour. Physical power-cycle testing is separate.
