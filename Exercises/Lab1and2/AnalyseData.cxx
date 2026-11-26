// SUPA C++ Assignment 1
// Author: M. De Santi (UWS)
// Date: 26/11/2026
//
// This is the main steering program for analysing 2D coordinate data
//
// User selects operation from the menu
// Results are displayed and saved to respective file
//
// Compile: make
//     Run: ./AnalyseData

#include "AnalyseData.h"
#include "CustomFunctions.h"
#include <iostream>
#include <sstream>

int main()
{
    std::vector<double> xValues;
    std::vector<double> yValues;

    // Read input data
    if (!readData("input2D_float.txt", xValues, yValues))
    {
        return 1;
    }

    std::cout << "Total data points: "
              << xValues.size() << '\n';

    // Repeat until user chooses to exit
    while (true)
    {
        displayMenu();

        int choice;

        if (!readInteger(choice))
        {
            if (std::cin.eof())
            {
                return 0;
            }

            continue;
        }

        switch (choice)
        {
        case 1:
        {
            int N;

            std::cout << "\nHow many data points would you like to print?\n\n";

            if (!readInteger(N))
            {
                break;
            }

            std::cout << '\n';

            printData(xValues, yValues, N);

            std::cout << '\n';

            saveData("Outputs/Coordinates.txt",
                     xValues, yValues, N);

            std::cout << '\n';

            break;
        }

        case 2:
        {
            std::vector<double> magnitudes =
                calculateMagnitude(xValues, yValues);

            std::cout << "\nVector magnitudes:\n\n";

            printData(magnitudes);

            std::cout << '\n';

            saveData("Outputs/Magnitudes.txt", magnitudes);

            std::cout << '\n';

            break;
        }

        case 3:
        {
            std::vector<double> xErrors;
            std::vector<double> yErrors;

            if (!readData("error2D_float.txt",
                          xErrors, yErrors))
            {
                break;
            }

            std::string equation =
                leastSquares(xValues, yValues, yErrors);

            std::cout << '\n';

            printData(equation);

            std::cout << '\n';

            saveData("Outputs/LeastSquares.txt", equation);

            std::cout << '\n';

            break;
        }

        case 4:
        {
            std::vector<double> powers =
                calculatePowers(xValues, yValues);

            std::cout << "\nRecursive powers:\n\n";

            printData(powers);

            std::cout << '\n';

            saveData("Outputs/Powers.txt", powers);

            std::cout << '\n';

            break;
        }

        case 5:
        {

            std::cout << '\n';

            clearFile("Outputs/Coordinates.txt");
            clearFile("Outputs/Magnitudes.txt");
            clearFile("Outputs/LeastSquares.txt");
            clearFile("Outputs/Powers.txt");

            std::cout << '\n';

            break;
        }
        case 0:
        {
            std::cout << '\n';
            
            std::cout << "Exiting program.\n\n";

            return 0;
        }

        default:
        {
            std::cout << "\nInvalid choice. Please try again.\n\n";
            continue;
        }
        }

        // Ask whether user wants to continue
        std::string answer;

        while (true)
        {
            std::cout << "\nWould you like to perform another operation? (y/n): ";

            if (!std::getline(std::cin, answer))
            {
                return 0;
            }

            if (answer == "y" || answer == "Y")
            {
                break;
            }
            else if (answer == "n" || answer == "N")
            {
                std::cout << "Exiting program.\n";
                return 0;
            }
            else
            {
                std::cout << "\nInvalid response. Please enter y or n.\n\n";
            }
        }
    }

    return 0;
}

// Display available operations
void displayMenu()
{
    std::cout << "\nSelect an operation:\n\n";
    std::cout << "1. Print N data points\n";
    std::cout << "2. Calculate vector magnitudes\n";
    std::cout << "3. Fit straight line\n";
    std::cout << "4. Calculate x^y\n";
    std::cout << "5. Clear all output files\n\n";
    std::cout << "0. Exit\n\n";
    std::cout << "Enter your choice: ";
}

// Read and validate an integer from user
bool readInteger(int &value)
{
    std::string input;

    if (!std::getline(std::cin, input))
    {
        return false;
    }

    std::istringstream inputStream(input);

    char extra;

    // Reject invalid integers and additional characters
    if (!(inputStream >> value) || inputStream >> extra)
    {
        std::cout << "\nInvalid input. Please enter an integer.\n";
        return false;
    }

    return true;
}
