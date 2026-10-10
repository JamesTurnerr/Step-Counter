# STM32 Step Counter

A wearable-style step counter built on an **STM32 NUCLEO-64 (MB2046)** board featuring the **STM32C071RBT6** microcontroller, with a custom in-house daughterboard, developed for [ENCE361 Embedded Systems 1](https://courseinfo.canterbury.ac.nz/GetCourseDetails.aspx?course=ENCE361&occurrence=26S1(C)&year=2026) at the University of Canterbury.

<img width="965" height="724" alt="STM32 step counter running on the NUCLEO-64 board with daughterboard" src="https://github.com/user-attachments/assets/60b1c5bb-3047-4c23-b907-52f8d31724f4" />

## Overview

The device counts steps using an inertial measurement unit and gives the user visual and audible feedback on their progress towards a configurable step goal. A joystick-driven UI on the OLED display lets the user switch between different views of their progress, and a potentiometer is used to adjust the goal.

## Features

- **Step detection** using the onboard IMU
- **Multiple progress views**, cycled with the joystick:
  - Total step count
  - Distance travelled, in metres or yards
  - Progress as a percentage or fraction of the goal
- **Adjustable step goal** – a dedicated settings view lets the user set their goal in increments of 50 steps using the potentiometer
- **Goal notification** – when the goal is reached, the user is alerted on the display and through the piezo buzzer
- **LED and button feedback** for status and input

## Hardware

| Component | Purpose |
|---|---|
| STM32 NUCLEO-64 (MB2046) with STM32C071RBT6 | Main microcontroller board |
| Custom daughterboard | Houses the peripherals below |
| Inertial measurement unit (IMU) | Detects steps from acceleration data |
| OLED display | Shows the UI and progress |
| Joystick | Navigates between UI states |
| Potentiometer | Sets the step goal |
| Piezoelectric buzzer | Audible goal notification |
| LEDs & buttons | Status indication and user input |

## Getting Started

**Requirements:** [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html) 2.0.0

1. Clone the repository
2. In STM32CubeIDE, choose **File → Import → Existing Projects into Workspace** and select the cloned folder
3. Connect the NUCLEO-64 board (with the daughterboard attached) over USB
4. Build the project and click **Run** to flash it to the board

## Authors

- James
- Mark Watkins

## Acknowledgements

Developed as part of ENCE361 Embedded Systems 1, University of Canterbury.
