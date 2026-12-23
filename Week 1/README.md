# 🔐 ESP32 Keypad Smart Lock

A password-based electronic door lock system developed using ESP32 and
embedded hardware components.

## Wokwi Simulation

https://wokwi.com/projects/484179203422366721

## Components Used

-   ESP32 DevKit V1
-   4×4 Matrix Keypad
-   16×2 I2C LCD
-   SG90 Servo Motor
-   Buzzer
-   Red and Green LEDs
-   220Ω Resistors

## Pin Configuration

  Component        ESP32 GPIO
  ---------------- ----------------
  Keypad Rows      13, 14, 27, 26
  Keypad Columns   25, 33, 32, 23
  LCD SDA          21
  LCD SCL          22
  Servo            18
  Buzzer           19
  Green LED        4
  Red LED          5

## Features

-   Four-digit password authentication.
-   Servo-based door locking and unlocking.
-   Automatic relocking after 5 seconds.
-   LCD status display.
-   LED and buzzer notifications.
-   `*` to clear password and `#` to submit.

**Default Password:** `1234`

## Technologies

ESP32 \| Embedded C/C++ \| Arduino IDE \| Wokwi

**Category:** Embedded Systems \| Electronics \| Access Control
