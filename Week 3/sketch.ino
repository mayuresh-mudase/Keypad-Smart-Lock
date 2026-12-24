
#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <Preferences.h>

// ==================================================
//                 PIN CONFIGURATION
// ==================================================

// LCD
#define SDA_PIN 21
#define SCL_PIN 22

// Servo
#define SERVO_PIN 18

// Buzzer
#define BUZZER_PIN 19

// LEDs
#define GREEN_LED 4
#define RED_LED 5

// ==================================================
//                  COMPONENTS
// ==================================================

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo doorServo;

Preferences preferences;

// Keypad configuration
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {13, 14, 27, 26};
byte colPins[COLS] = {25, 33, 32, 23};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// ==================================================
//                 FSM STATE DEFINITIONS
// ==================================================

enum LockState {
  LOCKED,
  ENTERING,
  UNLOCKED,
  LOCKOUT,

  CHANGE_OLD_PIN,
  CHANGE_NEW_PIN,
  CONFIRM_NEW_PIN
};

LockState currentState = LOCKED;

// ==================================================
//                  SYSTEM SETTINGS
// ==================================================

String correctPIN = "1234";

String enteredPIN = "";
String newPIN = "";

const int PIN_LENGTH = 4;

const int LOCK_ANGLE = 0;
const int UNLOCK_ANGLE = 90;

const int MAX_ATTEMPTS = 3;

const unsigned long AUTO_LOCK_TIME = 10000;
const unsigned long LOCKOUT_TIME = 30000;

unsigned long stateStartTime = 0;

int failedAttempts = 0;

// EEPROM/NVS status
bool storageReady = false;

// Temporary LCD feedback
bool messageActive = false;
unsigned long messageEndTime = 0;

// ==================================================
//                    BUZZER
// ==================================================

void beep(int duration) {

  digitalWrite(BUZZER_PIN, HIGH);
  delay(duration);
  digitalWrite(BUZZER_PIN, LOW);

}

// ==================================================
//                PIN VALIDATION
// ==================================================

bool validPIN(String pin) {

  if (pin.length() != PIN_LENGTH) {
    return false;
  }

  for (int i = 0; i < pin.length(); i++) {

    if (pin[i] < '0' || pin[i] > '9') {
      return false;
    }

  }

  return true;
}

// ==================================================
//                 LCD FUNCTIONS
// ==================================================

void showLocked() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("DOOR LOCKED");

  lcd.setCursor(0, 1);
  lcd.print("A: Change PIN");

}

void showPinEntry(String title) {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(title);

  lcd.setCursor(0, 1);
  lcd.print("PIN: ");

  for (int i = 0; i < enteredPIN.length(); i++) {
    lcd.print("*");
  }

}

void showUnlocked() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("ACCESS GRANTED");

  lcd.setCursor(0, 1);
  lcd.print("Door Unlocked");

}

void showLockout() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SYSTEM LOCKOUT");

  lcd.setCursor(0, 1);
  lcd.print("Wait 30 seconds");

}

// ==================================================
//              TEMPORARY LCD MESSAGE
// ==================================================

void showMessage(String line1, String line2,
                 unsigned long duration) {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(line1);

  lcd.setCursor(0, 1);
  lcd.print(line2);

  messageActive = true;
  messageEndTime = millis() + duration;

}

// ==================================================
//                 STATE TRANSITION
// ==================================================

void changeState(LockState newState) {

  currentState = newState;

  stateStartTime = millis();

  messageActive = false;

  Serial.print("STATE: ");

  switch (currentState) {

    case LOCKED:

      doorServo.write(LOCK_ANGLE);

      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);

      enteredPIN = "";

      showLocked();

      Serial.println("LOCKED");

      break;

    case ENTERING:

      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);

      showPinEntry("ENTER PIN");

      Serial.println("ENTERING");

      break;

    case UNLOCKED:

      doorServo.write(UNLOCK_ANGLE);

      digitalWrite(RED_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);

      showUnlocked();

      beep(150);

      Serial.println("UNLOCKED");

      break;

    case LOCKOUT:

      enteredPIN = "";
      newPIN = "";

      doorServo.write(LOCK_ANGLE);

      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);

      showLockout();

      beep(500);

      Serial.println("LOCKOUT");

      break;

    case CHANGE_OLD_PIN:

      enteredPIN = "";

      showPinEntry("ENTER OLD PIN");

      Serial.println("CHANGE OLD PIN");

      break;

    case CHANGE_NEW_PIN:

      enteredPIN = "";

      showPinEntry("ENTER NEW PIN");

      Serial.println("CHANGE NEW PIN");

      break;

    case CONFIRM_NEW_PIN:

      enteredPIN = "";

      showPinEntry("CONFIRM NEW PIN");

      Serial.println("CONFIRM NEW PIN");

      break;

  }

}

// ==================================================
//             FAILED ATTEMPT MANAGEMENT
// ==================================================

void failedAuthentication(String message) {

  failedAttempts++;

  enteredPIN = "";

  Serial.print("Failed attempts: ");
  Serial.println(failedAttempts);

  if (failedAttempts >= MAX_ATTEMPTS) {

    changeState(LOCKOUT);

  }
  else {

    changeState(LOCKED);

    showMessage(
      message,
      "Attempts: " + String(failedAttempts),
      1500
    );

    beep(250);

  }

}

// ==================================================
//                NORMAL PIN CHECK
// ==================================================

void verifyPIN() {

  if (enteredPIN == correctPIN) {

    enteredPIN = "";

    failedAttempts = 0;

    changeState(UNLOCKED);

  }
  else {

    failedAuthentication("WRONG PIN");

  }

}

// ==================================================
//                CHANGE OLD PIN
// ==================================================

void verifyOldPIN() {

  if (enteredPIN == correctPIN) {

    enteredPIN = "";

    failedAttempts = 0;

    changeState(CHANGE_NEW_PIN);

    showMessage(
      "OLD PIN CORRECT",
      "Enter New PIN",
      1000
    );

  }
  else {

    newPIN = "";

    failedAuthentication("WRONG OLD PIN");

  }

}

// ==================================================
//                 SAVE NEW PIN
// ==================================================

void saveNewPIN() {

  if (!storageReady) {

    enteredPIN = "";
    newPIN = "";

    changeState(LOCKED);

    showMessage(
      "STORAGE ERROR",
      "PIN Not Saved",
      2000
    );

    return;

  }

  size_t written = preferences.putString(
    "pin",
    newPIN
  );

  if (written == 0) {

    enteredPIN = "";
    newPIN = "";

    changeState(LOCKED);

    showMessage(
      "STORAGE ERROR",
      "PIN Not Saved",
      2000
    );

    return;

  }

  // Update active PIN only after successful save
  correctPIN = newPIN;

  enteredPIN = "";
  newPIN = "";

  failedAttempts = 0;

  Serial.println("New PIN saved successfully");

  changeState(LOCKED);

  showMessage(
    "PIN UPDATED",
    "Successfully Saved",
    2000
  );

}

// ==================================================
//              VERIFY NEW PIN
// ==================================================

void verifyNewPIN() {

  newPIN = enteredPIN;

  enteredPIN = "";

  changeState(CONFIRM_NEW_PIN);

}

// ==================================================
//             CONFIRM NEW PIN
// ==================================================

void confirmNewPIN() {

  if (enteredPIN == newPIN) {

    enteredPIN = "";

    saveNewPIN();

  }
  else {

    enteredPIN = "";
    newPIN = "";

    changeState(CHANGE_NEW_PIN);

    showMessage(
      "PIN MISMATCH",
      "Try Again",
      1500
    );

    beep(250);

  }

}

// ==================================================
//                 KEYPAD HANDLER
// ==================================================

void handleKeypad(char key) {

  // Start PIN change process
  if (currentState == LOCKED && key == 'A') {

    changeState(CHANGE_OLD_PIN);

    return;

  }

  // Accept input only in PIN-entry states
  if (
    currentState != ENTERING &&
    currentState != CHANGE_OLD_PIN &&
    currentState != CHANGE_NEW_PIN &&
    currentState != CONFIRM_NEW_PIN
  ) {

    return;

  }

  // Clear PIN
  if (key == '*') {

    enteredPIN = "";

    switch (currentState) {

      case ENTERING:
        showPinEntry("ENTER PIN");
        break;

      case CHANGE_OLD_PIN:
        showPinEntry("ENTER OLD PIN");
        break;

      case CHANGE_NEW_PIN:
        showPinEntry("ENTER NEW PIN");
        break;

      case CONFIRM_NEW_PIN:
        showPinEntry("CONFIRM NEW PIN");
        break;

      default:
        break;

    }

    return;

  }

  // Submit PIN
  if (key == '#') {

    if (enteredPIN.length() != PIN_LENGTH) {

      showMessage(
        "ENTER 4 DIGITS",
        "Try Again",
        1000
      );

      return;

    }

    switch (currentState) {

      case ENTERING:

        verifyPIN();

        break;

      case CHANGE_OLD_PIN:

        verifyOldPIN();

        break;

      case CHANGE_NEW_PIN:

        verifyNewPIN();

        break;

      case CONFIRM_NEW_PIN:

        confirmNewPIN();

        break;

      default:

        break;

    }

    return;

  }

  // Numeric PIN input
  if (key >= '0' && key <= '9') {

    if (enteredPIN.length() < PIN_LENGTH) {

      enteredPIN += key;

      switch (currentState) {

        case ENTERING:
          showPinEntry("ENTER PIN");
          break;

        case CHANGE_OLD_PIN:
          showPinEntry("ENTER OLD PIN");
          break;

        case CHANGE_NEW_PIN:
          showPinEntry("ENTER NEW PIN");
          break;

        case CONFIRM_NEW_PIN:
          showPinEntry("CONFIRM NEW PIN");
          break;

        default:
          break;

      }

      beep(40);

    }

  }

}

// ==================================================
//                      SETUP
// ==================================================

void setup() {

  Serial.begin(115200);

  // LCD initialization
  Wire.begin(SDA_PIN, SCL_PIN);

  lcd.init();
  lcd.backlight();

  // GPIO initialization
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  // Servo initialization
  doorServo.setPeriodHertz(50);

  doorServo.attach(
    SERVO_PIN,
    500,
    2400
  );

  // Preferences initialization
  storageReady = preferences.begin(
    "smartlock",
    false
  );

  if (storageReady) {

    String savedPIN = preferences.getString(
      "pin",
      "1234"
    );

    if (validPIN(savedPIN)) {

      correctPIN = savedPIN;

      Serial.println("Saved PIN loaded");

    }
    else {

      correctPIN = "1234";

      Serial.println("Invalid stored PIN; using default");

    }

  }
  else {

    correctPIN = "1234";

    Serial.println("NVS initialization failed");

  }

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SMART DOOR LOCK");

  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  delay(1500);

  changeState(LOCKED);

  Serial.println("-------------------------");
  Serial.println("SMART LOCK READY");
  Serial.println("Default PIN: 1234 (first boot)");
  Serial.println("Press A to change PIN");
  Serial.println("-------------------------");

}

// ==================================================
//                    MAIN LOOP
// ==================================================

void loop() {

  unsigned long currentTime = millis();

  // --------------------------------
  // UNLOCKED TIMER: 10 SECONDS
  // --------------------------------

  if (currentState == UNLOCKED) {

    if (
      currentTime - stateStartTime >=
      AUTO_LOCK_TIME
    ) {

      changeState(LOCKED);

    }

    return;

  }

  // --------------------------------
  // LOCKOUT TIMER: 30 SECONDS
  // --------------------------------

  if (currentState == LOCKOUT) {

    if (
      currentTime - stateStartTime >=
      LOCKOUT_TIME
    ) {

      failedAttempts = 0;

      changeState(LOCKED);

      Serial.println("LOCKOUT FINISHED");

    }

    return;

  }

  // --------------------------------
  // TEMPORARY LCD MESSAGE
  // --------------------------------

  if (messageActive) {

    if (
      (long)(currentTime - messageEndTime) >= 0
    ) {

      messageActive = false;

      // Restore the current state's screen
      if (currentState == LOCKED) {

        showLocked();

      }
      else if (currentState == CHANGE_NEW_PIN) {

        showPinEntry("ENTER NEW PIN");

      }

    }
    else {

      return;

    }

  }

  // --------------------------------
  // KEYPAD INPUT
  // --------------------------------

  char key = keypad.getKey();

  if (key) {

    Serial.print("Key: ");
    Serial.println(key);

    // First numeric key starts PIN entry
    if (
      currentState == LOCKED &&
      key >= '0' && key <= '9'
    ) {

      enteredPIN = "";
      enteredPIN += key;

      changeState(ENTERING);

      beep(40);

      return;

    }

    handleKeypad(key);

  }

}
