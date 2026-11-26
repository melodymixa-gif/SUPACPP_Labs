# SUPA C++ Assignment 1

Author: M. De Santi (UWS)
Date: 26/11/2026

## Overview

This program reads and analyses 2D coordinate data through
an interactive terminal menu

## File structure

- AnalyseData.cxx - Main steering script
- AnalyseData.h - Steering script header file
- CustomFunctions.cxx - Custom function definitions
- CustomFunctions.h - Custom function declarations
- Makefile - Compilation instructions

## Compilation and execution

Navigate to the Exercises/Lab1and2 directory

Compile the program using:

bash make

Run the program using:

bash ./AnalyseData


To clean and recompile the program:

bash make clean
     make


## Menu options

- 1: Print N coordinate pairs
- 2: Calculate vector magnitudes
- 3: Perform least squares fitting and calculate chi-squared
- 4: Calculate x raised to rounded y using recursion
- 5: Clear the contents of the output files
- 0: Exit the program

## Additional features

- User input validation
- Input and output file error handling
- Formatted and aligned terminal output
- Multiple operations without restarting the program
- Option to clear previously saved results

## Input files

- input2D_float.txt
- error2D_float.txt

## Output files

Results are saved in the Outputs directory:

- Coordinates.txt
- Magnitudes.txt
- LeastSquares.txt
- Powers.txt

The least squares calculation uses an unweighted fit,
with y uncertainties used to calculate chi-squared

The program should be executed from the Lab1and2 directory,
with the input files and Outputs directory present