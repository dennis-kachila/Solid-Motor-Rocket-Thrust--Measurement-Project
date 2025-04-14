//
//    FILE: HX_calibration.ino
//  AUTHOR: Rob Tillaart
// PURPOSE: HX711 calibration demo for load cell
//     URL: https://github.com/RobTillaart/HX711
//
//  This program demonstrates how to calibrate the HX711 load cell amplifier.
//  It calculates the offset and scale factor for accurate weight measurement.
//
//  NOTE: Ensure the HX711 library is installed before using this code.
//        Library URL: https://github.com/RobTillaart/HX711

// Project Author: Dennis Kachila

#include "HX711.h"

// Create an instance of the HX711 class
HX711 myScale;

// Define the data and clock pins for the HX711
const uint8_t dataPin = 6;  // Data pin connected to HX711
const uint8_t clockPin = 7; // Clock pin connected to HX711

// Variables for timing and calculations
uint32_t start, stop;
volatile float f; // Unused variable, consider removing if not needed

/**
 * @brief Arduino setup function. Initializes serial communication and HX711.
 */
void setup()
{
  // Initialize serial communication
  Serial.begin(9600);
  Serial.println(__FILE__); // Print the file name for reference
  Serial.print("LIBRARY VERSION: ");
  Serial.println(HX711_LIB_VERSION); // Print the HX711 library version
  Serial.println();

  // Initialize the HX711 with the specified pins
  myScale.begin(dataPin, clockPin);
}

/**
 * @brief Arduino loop function. Continuously runs the calibration process.
 */
void loop()
{
  calibrate(); // Call the calibration function
}

/**
 * @brief Calibrates the HX711 by determining the offset and scale factor.
 *        Prompts the user to remove weight, then place a known weight.
 */
void calibrate()
{
  Serial.println("\n\nCALIBRATION\n===========");
  Serial.println("Remove all weight from the load cell.");
  
  // Flush Serial input buffer
  while (Serial.available()) Serial.read();

  Serial.println("Press Enter when ready.\n");
  while (Serial.available() == 0); // Wait for user input

  // Determine zero weight offset
  Serial.println("Determining zero weight offset...");
  myScale.tare(20); // Average 20 measurements to determine tare weight
  uint32_t offset = myScale.get_offset();

  Serial.print("OFFSET: ");
  Serial.println(offset);
  Serial.println();

  Serial.println("Place a known weight on the load cell.");
  
  // Flush Serial input buffer
  while (Serial.available()) Serial.read();

  Serial.println("Enter the weight in whole grams and press Enter:");
  uint32_t weight = 0;

  // Read weight input from the user
  while (Serial.peek() != '\n')
  {
    if (Serial.available())
    {
      char ch = Serial.read();
      if (isdigit(ch)) // Check if the character is a digit
      {
        weight = weight * 10 + (ch - '0'); // Convert character to integer
      }
    }
  }
  Serial.print("WEIGHT: ");
  Serial.println(weight);

  // Calibrate the scale with the known weight
  myScale.calibrate_scale(weight, 20); // Average 20 measurements
  float scale = myScale.get_scale();

  Serial.print("SCALE:  ");
  Serial.println(scale, 6); // Print scale factor with 6 decimal places

  // Provide instructions for using the offset and scale in the project
  Serial.print("\nUse the following in your project setup:\n");
  Serial.print("scale.set_offset(");
  Serial.print(offset);
  Serial.print(");\nscale.set_scale(");
  Serial.print(scale, 6);
  Serial.println(");");

  Serial.println("\n\n");
}

//  -- END OF FILE --