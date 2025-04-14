# Solid Motor Rocket Thrust Measurement Project

## Overview
This project is designed to measure the thrust of a solid motor rocket using a load cell sensor and an HX711 load cell amplifier. The system includes hardware components for sensing and controlling the rocket motor ignition, as well as software to calibrate the load cell and measure thrust in real-time. The project also features a relay control for ignition, an LCD display for live feedback, and safety abort functionality.

## Hardware Components
The electronic system consists of the following key components:

- **Arduino Uno V2**: The main microcontroller board controlling the system.
- **Load Cell**: Sensor used to measure the force/thrust produced by the rocket motor.
- **HX711 Load Cell Amplifier**: Amplifies the signal from the load cell for accurate measurement.
- **LCD Display (LM016L) with I2C Expander (PCF8574)**: Displays thrust readings, status messages, and maximum thrust.
- **Relay (5V)**: Controls the ignition circuit for the rocket motor.
- **Igniter (12V)**: Used to ignite the rocket motor.
- **LED Indicator**: Provides visual feedback during operation.
- **Various Passive Components**: Resistors, capacitors, diodes, and transistors for signal conditioning and control.

### Bill of Materials (BOM)
The project uses 18 parts including capacitors, diodes, integrated circuits, resistors, transistors, and miscellaneous components such as the Arduino board, igniter, load cell, LCD, and relay. The total estimated cost is approximately KSH 3,695.

## Circuit Description
The Arduino Uno interfaces with the HX711 amplifier which reads the load cell output. The amplified signal is processed to calculate thrust in Newtons. The LCD display is connected via I2C using the PCF8574 expander to show real-time thrust, maximum thrust, and status messages.

A relay controlled by the Arduino switches the igniter on and off. Safety features include an abort function triggered by a switch input. The circuit also includes an LED indicator for visual status.

## Software Description

### Calibration Sketch (`CALIBRARTION/HX_calibration/HX_calibration.ino`)
This Arduino sketch calibrates the HX711 load cell amplifier by determining the offset and scale factor. The user is prompted to remove all weight, then place a known weight on the load cell. The sketch calculates and outputs the calibration parameters to be used in the measurement sketch.

Key features:
- Uses the HX711 library by Rob Tillaart.
- Serial interface for user input and calibration feedback.
- Calculates tare offset and scale factor for accurate weight measurement.

### Measurement Sketch (`MeasuringV3/HX_MeasureFinal/HX_MeasureFinal.ino`)
This sketch performs real-time thrust measurement during rocket motor testing.

Key features:
- Reads thrust data from the HX711 load cell amplifier.
- Displays current thrust and maximum thrust on the LCD and serial monitor.
- Relay control for ignition with a countdown and abort functionality.
- Safety abort switch to stop ignition sequence.
- Uses HX711 and LiquidCrystal_I2C libraries.

## Usage Instructions

### Calibration
1. Upload the calibration sketch to the Arduino.
2. Open the serial monitor at 9600 baud.
3. Follow the prompts to remove all weight and press Enter.
4. Place a known weight on the load cell and enter its value.
5. Note the offset and scale values printed; use these in the measurement sketch.

### Measurement
1. Upload the measurement sketch to the Arduino.
2. Ensure the hardware is connected as per the circuit diagram.
3. Use the switches to control relay and display maximum thrust.
4. Monitor thrust readings on the LCD and serial monitor.
5. Use the abort switch to safely stop the ignition sequence if needed.

## Project Structure

```
.
├── CALIBRARTION/
│   └── HX_calibration/
│       └── HX_calibration.ino       # Calibration Arduino sketch
├── MeasuringV3/
│   └── HX_MeasureFinal/
│       └── HX_MeasureFinal.ino      # Thrust measurement Arduino sketch
├── Proteus Circuit Simulation/
│   ├── Bill Of Materials electronicSystem.pdf  # BOM document
│   ├── electronicSystemDiagram.pdf              # Circuit schematic
│   ├── electronicSystem.pdsprj                   # Proteus project file
│   └── Project Backups/                           # Backup files
└── README.md                                     # This file
```

## Libraries Used
- [HX711 Library by Rob Tillaart](https://github.com/RobTillaart/HX711)
- [LiquidCrystal_I2C Library](https://github.com/johnrickman/LiquidCrystal_I2C)

## References
- HX711 Load Cell Amplifier Datasheet
- Arduino Uno Documentation
- Proteus Circuit Simulation Software

---

This project provides a complete solution for measuring and analyzing the thrust of a solid motor rocket, combining hardware design, software calibration, and real-time measurement with safety features.
