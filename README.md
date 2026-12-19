# Traffic-Light-Project
Final Project for CET2411 HW3 - Nicole Tenempaguay
# Smart Traffic Light and Pedestrian Crossing System

## Project Description

The Smart Traffic Light and Pedestrian Crossing System is a project developed using a Raspberry Pi Pico 2 W and C++. The purpose of this project is to demonstrate how a microcontroller can control vehicle traffic lights and provide a safe crossing signal for pedestrians.

The system uses five LEDs and a pushbutton. When a pedestrian presses the button, the vehicle traffic light changes to yellow and then red. The pedestrian green light turns on for five seconds, allowing time to cross. After the crossing period, the pedestrian red light turns on and vehicle traffic resumes.

## Features

- Three vehicle traffic lights: red, yellow, and green.
- Two pedestrian lights: red and green.
- Pushbutton to request a pedestrian crossing.
- Automatic pedestrian crossing sequence.
- Timed traffic light changes.
- USB Serial Monitor for displaying system messages.
- Serial commands for manually changing and checking traffic light states.

## Hardware Components

| Component | Quantity |
|---|---:|
| Raspberry Pi Pico 2 W | 1 |
| Red LEDs | 2 |
| Yellow LED | 1 |
| Green LEDs | 2 |
| Pushbutton | 1 |
| 220Ω resistors | 5 |
| Breadboard | 1 |
| Jumper wires | Several |
| USB cable | 1 |

## GPIO Pin Assignments

| Component | GPIO Pin |
|---|---|
| Vehicle Green LED | GP15 |
| Vehicle Yellow LED | GP10 |
| Vehicle Red LED | GP5 |
| Pedestrian Green LED | GP11 |
| Pedestrian Red LED | GP12 |
| Pushbutton | GP16 |

The LEDs are connected through resistors to protect them. The pushbutton connects GP16 to GND and uses the Pico's internal pull-up resistor.

## Software and Dependencies

The project was programmed in C++ using the Raspberry Pi Pico SDK.

Required software and libraries:

- Raspberry Pi Pico SDK 2.3.1
- C++ compiler and CMake
- Raspberry Pi Pico toolchain
- Pico standard library (`pico/stdlib.h`)
- C++ standard libraries: `iostream`, `string`, `sstream`, `vector`, and `stdexcept`

The Pico SDK can be obtained from the official Raspberry Pi documentation:

https://www.raspberrypi.com/documentation/microcontrollers/c_sdk.html

The standard C++ libraries are included with the compiler.

## Project Files

- `signal.cpp` – Main C++ source code containing the LED and SIGNAL classes, GPIO setup, button detection, and traffic light sequence.
- `CMakeLists.txt` – CMake configuration used to build the project.
- `pico_sdk_import.cmake` – Imports the Raspberry Pi Pico SDK when included in the project setup.
- `images/` – Contains the circuit diagram and physical prototype photograph.

The LED and SIGNAL classes are both included in `signal.cpp`, so separate header files are not required.

## How the System Works

1. The system starts with the vehicle green light ON and pedestrian red light ON.
2. A pedestrian presses the pushbutton connected to GP16.
3. The vehicle yellow light turns ON for 2 seconds.
4. The vehicle red light turns ON for 1 second.
5. The pedestrian green light turns ON for 5 seconds.
6. The pedestrian red light turns ON for 1 second.
7. The vehicle green light turns ON again.

The system continuously checks for pedestrian button presses and Serial Monitor commands.

## Serial
