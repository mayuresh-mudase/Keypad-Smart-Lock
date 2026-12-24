# ESP32 Keypad Smart Lock – State Diagram

```mermaid
stateDiagram-v2
    [*] --> LOCKED

    LOCKED --> ENTERING: Numeric key pressed

    ENTERING --> ENTERING: Numeric key / Mask PIN
    ENTERING --> ENTERING: * / Clear PIN

    ENTERING --> UNLOCKED: # / Correct PIN
    ENTERING --> LOCKED: # / Wrong PIN (below 3 attempts)
    ENTERING --> LOCKOUT: # / Third wrong attempt

    UNLOCKED --> LOCKED: 10 seconds elapsed

    LOCKOUT --> LOCKED: 30 seconds elapsed
```

## State Descriptions

| State | Description |
|---|---|
| `LOCKED` | Door is locked; waiting for PIN input. |
| `ENTERING` | User enters a PIN; digits are masked on the LCD. |
| `UNLOCKED` | Correct PIN accepted; servo unlocks the door. |
| `LOCKOUT` | Three consecutive incorrect PIN attempts; keypad input is disabled for 30 seconds. |

## State Transitions

- `LOCKED` → `ENTERING`: A numeric key is pressed.
- `ENTERING` → `ENTERING`: A numeric key is pressed or `*` clears the PIN.
- `ENTERING` → `UNLOCKED`: The correct PIN is submitted with `#`.
- `ENTERING` → `LOCKED`: An incorrect PIN is submitted, with fewer than three failed attempts.
- `ENTERING` → `LOCKOUT`: The third consecutive incorrect PIN is submitted.
- `UNLOCKED` → `LOCKED`: The 10-second auto-lock timer expires.
- `LOCKOUT` → `LOCKED`: The 30-second lockout timer expires.

**Configuration:** 4-digit PIN, 3 failed attempts before lockout, 10-second unlock duration, and 30-second lockout duration.
