
#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

// ========== PIN CONFIGURATION ==========

#define SDA_PIN 21
#define SCL_PIN 22

#define SERVO_PIN 18
#define BUZZER_PIN 19

#define GREEN_LED 4
#define RED_LED 5

// ========== COMPONENTS ==========

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo doorServo;

// Keypad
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

// ========== FSM STATES ==========

enum LockState {
  LOCKED,
  ENTERING,
  UNLOCKED,
  LOCKOUT
};

LockState currentState = LOCKED;

// ========== SETTINGS ==========

String correctPIN = "1234";
String enteredPIN = "";

const int PIN_LENGTH = 4;

const int LOCK_ANGLE = 0;
const int UNLOCK_ANGLE = 90;

const int MAX_ATTEMPTS = 3;

const unsigned long AUTO_LOCK_TIME = 10000;
const unsigned long LOCKOUT_TIME = 30000;

unsigned long stateStartTime = 0;

int failedAttempts = 0;

// ========== BUZZER ==========

void beep(int duration) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(duration);
  digitalWrite(BUZZER_PIN, LOW);
}

// ========== STATE DISPLAY ==========

void showLocked() {

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DOOR LOCKED");

  lcd.setCursor(0, 1);
  lcd.print("Enter PIN");

}

void showEntering() {

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ENTER PIN");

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

// ========== STATE TRANSITION ==========

void changeState(LockState newState) {

  currentState = newState;
  stateStartTime = millis();

  switch (currentState) {

    case LOCKED:

      doorServo.write(LOCK_ANGLE);

      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);

      showLocked();
      break;

    case ENTERING:

      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);

      showEntering();
      break;

    case UNLOCKED:

      doorServo.write(UNLOCK_ANGLE);

      digitalWrite(RED_LED, LOW);
      digitalWrite(GREEN_LED, HIGH);

      showUnlocked();

      beep(150);
      break;

    case LOCKOUT:

      enteredPIN = "";

      doorServo.write(LOCK_ANGLE);

      digitalWrite(RED_LED, HIGH);
      digitalWrite(GREEN_LED, LOW);

      showLockout();

      beep(500);
      break;
  }
}

// ========== PIN VERIFICATION ==========

void verifyPIN() {

  if (enteredPIN == correctPIN) {

    failedAttempts = 0;
    enteredPIN = "";

    changeState(UNLOCKED);

  }
  else {

    failedAttempts++;

    enteredPIN = "";

    beep(300);

    if (failedAttempts >= MAX_ATTEMPTS) {

      changeState(LOCKOUT);

    }
    else {

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("WRONG PIN");

      lcd.setCursor(0, 1);
      lcd.print("Attempts: ");
      lcd.print(failedAttempts);

      delay(1000);

      changeState(LOCKED);

    }
  }
}

// ========== SETUP ==========

void setup() {

  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);

  lcd.init();
  lcd.backlight();

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  doorServo.setPeriodHertz(50);
  doorServo.attach(SERVO_PIN, 500, 2400);

  changeState(LOCKED);

  Serial.println("Smart Lock FSM Started");

}

// ========== MAIN LOOP ==========

void loop() {

  unsigned long currentTime = millis();

  // AUTOMATIC LOCK AFTER 10 SECONDS

  if (currentState == UNLOCKED) {

    if (currentTime - stateStartTime >= AUTO_LOCK_TIME) {

      changeState(LOCKED);

    }

    return;
  }

  // LOCKOUT TIMER

  if (currentState == LOCKOUT) {

    if (currentTime - stateStartTime >= LOCKOUT_TIME) {

      failedAttempts = 0;
      changeState(LOCKED);

    }

    return;
  }

  // KEYPAD INPUT

  char key = keypad.getKey();

  if (!key) {
    return;
  }

  // LOCKED -> ENTERING

  if (currentState == LOCKED) {

    if (key >= '0' && key <= '9') {

      enteredPIN = "";
      enteredPIN += key;

      changeState(ENTERING);

      beep(50);

    }

    return;
  }

  // ENTERING STATE

  if (currentState == ENTERING) {

    // CLEAR PIN

    if (key == '*') {

      enteredPIN = "";
      showEntering();

      return;

    }

    // SUBMIT PIN

    if (key == '#') {

      if (enteredPIN.length() == PIN_LENGTH) {

        verifyPIN();

      }
      else {

        lcd.clear();
        lcd.print("Enter 4 Digits");

        beep(200);
        delay(800);

        enteredPIN = "";
        changeState(LOCKED);

      }

      return;

    }

    // NUMERIC INPUT

    if (key >= '0' && key <= '9') {

      if (enteredPIN.length() < PIN_LENGTH) {

        enteredPIN += key;

        showEntering();

        beep(50);

      }

    }

  }

}
