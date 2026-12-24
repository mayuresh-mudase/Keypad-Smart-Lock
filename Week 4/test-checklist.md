# Week 4 – Smart Lock Test Checklist

**Project:** ESP32 Keypad Smart Lock  
**Platform:** Wokwi Simulator  
**Tester:** ____________________  
**Date:** ____________________

## Test Scenarios

| No. | Test scenario | Expected result | Actual result / observations | Status |
|---:|---|---|---|---|
| 1 | Enter the correct PIN and press `#`. | The lock unlocks, the servo moves to the unlock position, and the green LED indicates access granted. |  | NOT TESTED |
| 2 | Enter an incorrect PIN and press `#`. | Access is denied and the system remains locked. The failure indication is shown. |  | NOT TESTED |
| 3 | Enter three consecutive incorrect PINs. | The system enters lockout for 30 seconds. |  | NOT TESTED |
| 4 | Attempt PIN authentication during the lockout period. | Authentication is rejected or ignored while lockout is active. |  | NOT TESTED |
| 5 | Wait until the 30-second lockout expires. | The system exits lockout and allows PIN entry again. |  | NOT TESTED |
| 6 | Unlock the system and wait 10 seconds without further input. | The servo returns to the locked position automatically. |  | NOT TESTED |
| 7 | Start entering a PIN and press `*`. | The entered PIN is cleared. |  | NOT TESTED |
| 8 | Press `A` and enter the correct existing PIN. | The system accepts the old PIN and prompts for a new PIN. |  | NOT TESTED |
| 9 | Enter a new PIN and enter it again for confirmation. | If both entries match, the system saves the new PIN and displays a success message. |  | NOT TESTED |
| 10 | Restart the Wokwi simulation and enter the new PIN. | Verify whether the new PIN is retained and accepted after restart. |  | NOT TESTED |

## Test Summary

- Total scenarios: 10
- Passed: ______
- Failed: ______
- Not tested: ______

## Issues Found

Record any unexpected behaviour, error messages, or mismatches between the expected and actual results.

1. ______________________________________________________________
2. ______________________________________________________________
3. ______________________________________________________________

## Notes

- Mark a test as **PASS** only after observing the expected result.
- Mark a test as **FAIL** if the observed behaviour differs from the expected result.
- If a test cannot be completed, leave it as **NOT TESTED** and explain why.
- For Test 10, note that Wokwi simulation persistence may differ from actual ESP32 hardware NVS behaviour. A simulation restart alone does not prove physical power-cycle persistence.
