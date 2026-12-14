# Pixel Quest

https://youtu.be/2DbaxoB7OK4

## Overview

Pixel Quest is an embedded systems game developed using an Arduino Uno R3 (ATmega328P). The game uses an LCD, joystick, buttons, and an LED matrix to create an interactive gameplay experience.

The project uses multiple concurrent tasks and synchronous finite state machines to manage gameplay, user input, and hardware output.

## Hardware Requirements

The following components are required to build Pixel Quest:

| Component | Quantity |
|---|---:|
| Arduino Uno R3 | 1 |
| LCD1602 display | 1 |
| Joystick module | 1 |
| Button | 2 |
| 8x8 red LED matrix | 1 |
| SN74HC595N shift registers | 2 |
| RGB LED | 1 |
| 1k Resistor | 9 |
| 330 Resistor | 2 |
| 220 Resistor | 3 |
| Breadboard and jumper wires | As needed |
| 9v Battery | 1 |
| Snap-on Connector | 1 |
| Power Supply Module | 1 |
| Potentiometer | 1 |


### Wiring Diagram

![Pixel Quest Wiring Diagrams](docs/wiringDiagrams/wiringDiagram.png)

![Pixel Quest Wiring Diagrams](docs/wiringDiagrams/wiringPic.png)

Notes:
- The potentiometer is only used for the LCD's screen contrast
- The 1k resistors were used for the LED matrix/shift registers as well as the LCD to the positive
- The 220 resistors were used for the potentiometer and RGB LED
- The RGB LED may need different-value resistors to get the right mix of colors
- The buttons can use any-value resistors
- My LED matrix had a very odd pin configuration which might be different from others. However, they all follow the same idea

## Software Requirements

- Visual Studio Code
- PlatformIO IDE extension

## Setup and Installation

1. Install Visual Studio Code
2. Install the PlatformIO IDE extension from the VS Code Extensions marketplace
3. Make a new project in PlatformIO
4. Copy the files from my include folder to your project's include folder
5. Do the same for the src folder
6. Connect the Arduino Uno R3 to your computer.
7. Build and upload the project using PlatformIO.

No additional Arduino libraries or frameworks need to be installed beyond the dependencies specified in the project configuration.

### Task Diagrams

<!-- Insert task diagrams here -->
![Pixel Quest Wiring Diagrams](docs/taskDiagrams/taskDiagram.png)

![Pixel Quest Wiring Diagrams](docs/taskDiagrams/Rythm.png)

![Pixel Quest Wiring Diagrams](docs/taskDiagrams/LCD.png)

![Pixel Quest Wiring Diagrams](docs/taskDiagrams/button_Joy.png)

![Pixel Quest Wiring Diagrams](docs/taskDiagrams/color_LED_Matrix.png)

### Hardware Communication

The project interfaces with several hardware components:

- **LCD1602:** Displays game information and gameplay status.
- **Joystick:** Handles player input and menu navigation.
- **LED Matrix:** Displays player and enemy health.
- **Button:** Selects the player's choice or resets the game.
- **Shift Registers:** Control the LED matrix using fewer microcontroller pins.
- **RGB LED:** Provides visual status feedback.

## What I Learned

Through this project, I gained experience with:

- Designing and implementing synchronous finite state machines.
- Managing multiple concurrent tasks in an embedded system.
- Working with timer-based task scheduling.
- Interfacing with hardware peripherals using AVR C.
- Communicating with shift registers to control LED outputs.
- Integrating multiple hardware components into one system.
