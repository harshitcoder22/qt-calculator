# Qt Calculator

A calculator application built with C++ and Qt6. Has a dark theme and handles basic math operations.

## Features

- Addition, subtraction, multiplication, division
- Percentage and sign toggle
- Decimal input with proper handling
- Backspace, CE, and C buttons
- Shows error message when dividing by zero
- Dark themed interface

## Code Structure

The project has three main files plus the Qt project file:

- `main.cpp` - Application entry point
- `CalculatorWindow.h` - Class declaration
- `CalculatorWindow.cpp` - Class implementation
- `Calculator.pro` - Qt build configuration

## Building

Navigate to the project directory and run:
 qmake Calculator.pro
 make


On Windows with MinGW, use:
 qmake Calculator.pro
 mingw32-make

 
The executable will be in the `release` folder.
 
## Running

./release/Calculator.exe



## Dependencies

- Qt6 Widgets module
- C++17 compiler

## Notes

- The calculator uses double precision for calculations
- Results display up to 15 significant digits
- The UI is fixed at 400x600 pixels
