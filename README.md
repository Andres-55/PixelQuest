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

1. Install Visual Studio Code and the PlatformIO extension
2. Create a new PlatformIO project for the arduin Uno
3. Copy the include and src files into the corresponding folders in your project
4. Connect the Arduino Uno R3 to your computer.
5. Build and upload the project using PlatformIO.

No additional Arduino libraries or frameworks need to be installed beyond the dependencies specified in the project configuration.

### Task Diagrams

![Pixel Quest Wiring Diagrams](docs/taskDiagrams/taskDiagram.png)
- demonstrates how each task interacts with each other and what variables are shared


![Pixel Quest Wiring Diagrams](docs/taskDiagrams/Rythm.png)
### Rhythm
- generates the sequence of arrows used in the game
- waits for the game to start
- tells the LCD what to show and compares the player's input with the timing window
- computes the player's score


![Pixel Quest Wiring Diagrams](docs/taskDiagrams/LCD.png)
### LCD
- shows in-game text
- displays the arrow game
- gives info about the game like enemy stats and actions


![Pixel Quest Wiring Diagrams](docs/taskDiagrams/button_Joy.png)
### Button
- the left button waits for input to reset the game
- the right button waits for input to select a choice or move to the next screen


### Joy
- gets the input from the joystick
- waits for the player to return to the neutral position to start reading another input


![Pixel Quest Wiring Diagrams](docs/taskDiagrams/color_LED_Matrix.png)
### Color
- computes the color and PWM for the RGB LED based on certain actions in the game
  

### LED
- uses the color and PWM to know which pins to turn on and for how long
  

### Matrix
- reads the health of the player and enemy to display it on the matrix
- the top 3 rows depict the enemy's health
- the bottom 3 rows depict the player's health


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
