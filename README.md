# Wi-Fi Controlled Humanoid Robot

ESP32-based mobile humanoid robot prototype with wireless control and a display-based face. Developed as part of my R&D internship work at REES52.

## Project overview
- Remote movement commands through a Wi-Fi interface.
- OLED eyes and an LED mouth for visual expressions.
- DC motor locomotion using an L298N motor driver.

## Hardware
ESP32, two OLED displays, LED strip, four 12 V DC motors, motor driver and a suitable battery and regulated logic supply.

## Firmware
- [Arduino sketch](WIFI-Controlled_humanoid_Robot.ino)

## Getting started
1. Review the sketch for display libraries, pin assignments and Wi-Fi settings.
2. Select the matching ESP32 board in Arduino IDE and install the required libraries.
3. Verify the motor driver, logic voltage and power connections before uploading.
4. Test the web controls with wheels raised before operating on the floor.

## Scope
A prototype for wireless robot control and embedded hardware integration, not an autonomous humanoid.
