# threemouse

a spacemouse like mouse with 3-4 magnetic sensors, and a display + haptics

uses SpaceMouse Enterprise HID emulation over USB to provide access to many different apps supported AND the display shortcuts for the specific apps

![alt text](<media/Screenshot 2026-04-22 143642.png>)

## Features

- **More Precise Tracking (WIP)**: Will use constraint based solver to more correctly estimate 6 DoF pose instead of mathematical estimations
- **Display (WIP)**: Will show the app shortcuts (via Spacemouse HID emulation) in a radial menu and can also show settings and do stuff like volume control
- **Haptics**: Haptics for better feel :)

## Hardware Architecture

- **Microcontroller:** ESP32 (utilizing ESP-IDF for firmware)
- **Sensor Array:** 3x TLE493D-capable 3D magnetic sensors
- **I2C Multiplexing:** TCA9544A I2C switch to allow multiple I2C devices.
- **Buttons:** Buttons for things like opening the menu

## This project is still in progress

## Files

- `/firmware`: The firmware for the project, with an ESP-IDF project and tinyusb to emulate a spacemouse for maximum app support
- `/PCB`: The KiCad 10 schematic + PCB and production files
- `/CAD`: The CAD and 3D print files for the mouse

![alt text](<media/Screenshot 2026-04-21 160914.png>)
