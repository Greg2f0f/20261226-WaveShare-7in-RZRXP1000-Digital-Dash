# Work-In-Progress Digital Dash

This repository contains Arduino firmware for a Waveshare ESP32-S3 7-inch RGB touchscreen digital dash.

## Warning

**This project is unfinished and has not been fully tested.**

Use it only in a safe, controlled environment and at your own risk. It may contain incorrect readings, unstable display behavior, wiring or CAN bus errors, or unexpected shutdowns. Do not rely on it for rider, passenger, or vehicle safety-critical information.

Before using this firmware in or near a vehicle:

- Disconnect power and inspect all wiring.
- Verify voltages, grounds, CAN bus termination, and sensor connections.
- Test on a bench before vehicle installation.
- Keep original instruments and safety systems operational.
- Do not modify or operate it while the vehicle is moving.

## Hardware

- Waveshare ESP32-S3 7-inch capacitive touch display
- LVGL 8
- I2C
- CAN bus
- SD card
- BNO sensor
- RTC

## Development Status

The firmware is actively under development. Interfaces, configuration values, sensor handling, and display layouts may change without notice.

## Arduino Setup

Install the required ESP32 board support and the libraries used by the sketch in Arduino IDE or your preferred ESP32 development environment.

Open `20261213_WaveShare_7in_LVGL8_I2C_CAN_SD_BNO_add_RTC.ino`, review the board and panel configuration, verify the sketch, and upload it only after completing the safety checks above.
