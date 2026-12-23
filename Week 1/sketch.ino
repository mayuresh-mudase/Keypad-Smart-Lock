
#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>

// ---------------- PIN CONFIGURATION ----------------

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

// ---------------- COMPONENT OBJECTS ----------------

// LCD address: commonly 0x27 or 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servo
Servo doorServo;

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

// ---------------- PASSWORD SETTINGS ----------------

String correctPassword = "1234";
String enteredPassword = "";

const int PASSWORD_LENGTH = 4;

// Servo angles
const int LOCK_ANGLE = 0;
const int UNLOCK_ANGLE = 90;

// Auto-lock duration
const unsigned long UNLOCK_DURATION = 5000;

unsigned long unlockTime = 0;

bool isUnlocked = false;

// ---------------- BUZZER FUNCTION ----------------

void beep(int duration) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(duration);
  digitalWrite(BUZZER_PIN, LOW);
}

// ---------------- LOCK FUNCTION ----------------

void lockDoor() {

  doorServo.write(LOCK_ANGLE);

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  isUnlocked = false;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DOOR LOCKED");

  lcd.setCursor(0, 1);
  lcd.print("Enter Password");

  beep(100);
}

// ---------------- UNLOCK FUNCTION ----------------

void unlockDoor() {

  doorServo.write(UNLOCK_ANGLE);

  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  isUnlocked = true;

  unlockTime = millis();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ACCESS GRANTED");

  lcd.setCursor(0, 1);
  lcd.print("Door Unlocked");

  beep(150);
  delay(100);
  beep(150);
}

// ---------------- WRONG PASSWORD ----------------

void wrongPassword() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("ACCESS DENIED");

  lcd.setCursor(0, 1);
  lcd.print("Wrong Password");

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  beep(500);

  delay(1500);

  enteredPassword = "";

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DOOR LOCKED");

  lcd.setCursor(0, 1);
  lcd.print("Enter Password");
}

// ---------------- PASSWORD CHECK ----------------

void checkPassword() {

  if (enteredPassword == correctPassword) {

    unlockDoor();

  } else {

    wrongPassword();

  }

  enteredPassword = "";
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  // Initialize LCD
  Wire.begin(SDA_PIN, SCL_PIN);

  lcd.init();
  lcd.backlight();

  // Initialize LEDs and buzzer
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // Initialize servo
  doorServo.setPeriodHertz(50);
  doorServo.attach(SERVO_PIN, 500, 2400);

  // Initial locked state
  doorServo.write(LOCK_ANGLE);

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  // Welcome screen
  lcd.setCursor(0, 0);
  lcd.print("SMART DOOR LOCK");

  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  delay(2000);

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("DOOR LOCKED");

  lcd.setCursor(0, 1);
  lcd.print("Enter Password");

  Serial.println("Smart Lock Ready");
  Serial.println("Default Password: 1234");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  // Automatically lock after 5 seconds
  if (isUnlocked && millis() - unlockTime >= UNLOCK_DURATION) {

    lockDoor();

    return;
  }

  // Read keypad input
  char key = keypad.getKey();

  if (key) {

    // Ignore keypad input while door is unlocked
    if (isUnlocked) {
      return;
    }

    Serial.print("Key Pressed: ");
    Serial.println(key);

    // Clear entered password
    if (key == '*') {

      enteredPassword = "";

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("DOOR LOCKED");

      lcd.setCursor(0, 1);
      lcd.print("Enter Password");

      return;
    }

    // Submit password
    if (key == '#') {

      if (enteredPassword.length() == PASSWORD_LENGTH) {

        checkPassword();

      } else {

        lcd.clear();
        lcd.print("Enter 4 Digits");

        beep(300);
        delay(1000);

        enteredPassword = "";

        lcd.clear();
        lcd.print("DOOR LOCKED");
        lcd.setCursor(0, 1);
        lcd.print("Enter Password");
      }

      return;
    }

    // Accept numeric keys only
    if (key >= '0' && key <= '9') {

      if (enteredPassword.length() < PASSWORD_LENGTH) {

        enteredPassword += key;

        lcd.setCursor(0, 1);
        lcd.print("Password: ");

        for (int i = 0; i < enteredPassword.length(); i++) {
          lcd.print("*");
        }

        beep(50);
      }
    }
  }
}
