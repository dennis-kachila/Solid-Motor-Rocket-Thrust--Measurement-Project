//
//    FILE: HX_MeasureFinal.ino
// SOFTWARE: Used in Proteus/Arduino Board
//
// LICENSE: Open Source
// Author: Dennis Kachila
// This code is open source and free to use for any purpose.
//
// MODIFICATIONS:
// 1. Calibration function
// 2. Displaying measured weight on the LCD and serial monitor
// 3. Relay control based on switch input
// 4. Displaying thrust in Newtons
// 5. Abort functionality for safety
// 6. Maximum thrust tracking and display

#include "HX711.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD configuration: I2C address 0x20, 16 columns, 2 rows
LiquidCrystal_I2C lcd(0x20, 16, 2);

// Pin definitions
#define SW2 10       // Switch for relay control
#define SW3 9        // Switch to display max thrust
#define RELAY 11     // Relay control pin
#define LED 12       // LED indicator pin
#define DATA_PIN 6   // HX711 data pin
#define CLOCK_PIN 7  // HX711 clock pin

// Constants
const float BASELINE_THRUST_OFFSET = 3800 * 0.01; // 3800 grams converted to Newtons (38N). This represents mass that is subtracted from the thrust measurement. In this it was the Rocket Motor mass.
// This value should be adjusted based on the specific setup and calibration.

// Variables
volatile float currentThrust = 0.0; // Current measured thrust
float maxThrust = 0.0;              // Maximum measured thrust
bool isRelaySwitchedOn = true;      // Relay state

// HX711 instance
HX711 scale;

/**
 * @brief Arduino setup function. Initializes peripherals and performs calibration.
 */
void setup() {
  // Initialize serial communication
  Serial.begin(9600);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Display initial message on LCD
  lcd.print(" THRUST ");
  lcd.setCursor(0, 1);
  lcd.print(" MEASUREMENT ");
  delay(1000);
  lcd.clear();

  // Print setup information to serial monitor
  Serial.println(__FILE__);
  Serial.println("THRUST MEASUREMENT");

  // Initialize HX711
  scale.begin(DATA_PIN, CLOCK_PIN);
  scale.set_scale(55.02550433333); // Calibration factor (adjust as needed)
  scale.tare(20);                 // Reset scale to zero

  // Initialize pins
  pinMode(SW2, INPUT_PULLUP);  // Enable internal pull-up resistor for SW2
  pinMode(SW3, INPUT_PULLUP);  // Enable internal pull-up resistor for SW3
  pinMode(RELAY, OUTPUT);      // Set RELAY pin as OUTPUT
  pinMode(LED, OUTPUT);        // Set LED pin as OUTPUT

  // Turn off relay and LED initially
  digitalWrite(RELAY, LOW);
  digitalWrite(LED, LOW);
}

/**
 * @brief Arduino loop function. Handles thrust measurement and relay control.
 */
void loop() {
  // Check if SW3 is pressed to display max thrust
  if (digitalRead(SW3) == LOW) {
    displayMaxThrust();
  }

  // Check if SW2 is pressed to control relay
  if (digitalRead(SW2) == LOW) {
    handleRelayControl();
  } else {
    // Turn off relay and reset state
    digitalWrite(RELAY, LOW);
    digitalWrite(LED, LOW);
    isRelaySwitchedOn = true;
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("We are a GO!!");
    lcd.setCursor(3, 1);
    lcd.print("In........!!");
    delay(300);
  }
}

/**
 * @brief Displays the maximum thrust recorded on the LCD and serial monitor.
 */
void displayMaxThrust() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Max Thrust: ");
  lcd.setCursor(0, 1);
  lcd.print(maxThrust);
  lcd.print("N");
  Serial.print("Max Thrust: ");
  Serial.print(maxThrust);
  Serial.println("N");
  delay(500); // Allow user to read the display
  lcd.clear();
}

/**
 * @brief Handles relay control and thrust measurement.
 */
void handleRelayControl() {
  if (isRelaySwitchedOn) {
    int countdown = 10;

    while (countdown > 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("T - ");
      lcd.print(countdown);

      digitalWrite(LED, HIGH);
      delay(1000);
      digitalWrite(LED, LOW);
      delay(1000);

      // Abort functionality
      if (digitalRead(SW2) == HIGH) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Aborted!");
        delay(1000);
        lcd.clear();
        isRelaySwitchedOn = false;
        return;
      }

      // Ignition sequence
      if (countdown == 1) {
        lcd.clear();
        lcd.setCursor(2, 0);
        lcd.print("IGNITION!");
        delay(1000);
        lcd.clear();
        isRelaySwitchedOn = false;
      }

      countdown--;
    }
  }

  // Turn on relay and measure thrust
  digitalWrite(RELAY, HIGH);
  digitalWrite(LED, HIGH);
  measureThrust();
}

/**
 * @brief Measures thrust using the HX711 and updates the maximum thrust.
 */
void measureThrust() {
  // Calculate thrust in Newtons
  currentThrust = scale.get_units(1) * 0.01 - BASELINE_THRUST_OFFSET;

  // Display thrust on LCD and serial monitor
  lcd.setCursor(0, 0);
  lcd.print("Thrust");
  lcd.setCursor(0, 1);
  lcd.print(currentThrust);
  lcd.print("N");
  Serial.print("Thrust: ");
  Serial.print(currentThrust);
  Serial.println("N");

  // Update maximum thrust if current thrust is greater
  if (currentThrust > maxThrust) {
    maxThrust = currentThrust;
  }
}

// -- END OF FILE --


// Credits:

// LIBRARY: HX711
//  AUTHOR: Rob Tillaart
// PURPOSE: HX711 thrust measurement demo with LCD and relay control
//     URL: https://github.com/RobTillaart/HX711