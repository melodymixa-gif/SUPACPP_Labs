// SUPA C++ Assignment 1
// Author: M. De Santi (UWS)
// Date: 26/11/2026
//
// This file contains all the CustomFunctions definitions

#include "CustomFunctions.h"
#include <fstream>
#include <iostream>
#include <cmath>
#include <sstream>
#include <iomanip>

// Reading and storing coordinates
bool readData(const std::string &filename,
              std::vector<double> &xValues,
              std::vector<double> &yValues)
{
    std::ifstream dataFile(filename);

    if (!dataFile)
    {
        std::cerr << "Error: could not open " << filename << '\n';
        return false;
    }

    // Clear vectors before reading new data
    xValues.clear();
    yValues.clear();

    // Skip the header line
    std::string header;
    std::getline(dataFile, header);

    double x, y;
    char comma;

    // Read and store numerical coordinates
    while (dataFile >> x >> comma >> y)
    {
        xValues.push_back(x);
        yValues.push_back(y);
    }

    dataFile.close();

    return true;
}

// Print N data points
void printData(const std::vector<double> &xValues,
               const std::vector<double> &yValues,
               int N)
{
    // Check for empty dataset
    if (xValues.empty())
    {
        std::cout << "No data available.\n";
        return;
    }

    // Check for zero or negative input
    if (N <= 0)
    {
        std::cout << "Please enter a positive number.\n";
        return;
    }

    // If N exceeds the available data, print up to 5 points
    if (static_cast<size_t>(N) > xValues.size())
    {
        std::cout << "Warning: not enough data points. "
                  << "Printing up to the first 5 instead:\n\n";

        N = 5;

        if (xValues.size() < 5)
        {
            N = xValues.size();
        }
    }

    // Print the requested data points
    int rows = 5;
    int spacing = 22;

    for (int row = 0; row < rows && row < N; row++)
    {
        for (int i = row; i < N; i += rows)
        {
            std::ostringstream pair;
            pair << "(" << xValues[i] << ", " << yValues[i] << ")";

            std::cout << std::left
                      << std::setw(spacing)
                      << pair.str();
        }

        std::cout << '\n';
    }
}
// Overload for printing a vector of numerical values
void printData(const std::vector<double> &values)
{
    int rows = 5;
    int spacing = 15;

    for (int row = 0; row < rows; row++)
    {
        for (size_t i = row; i < values.size(); i += rows)
        {
            std::cout << std::left
                      << std::setw(spacing)
                      << values[i];
        }

        std::cout << '\n';
    }
}

// Overload for printing a string
void printData(const std::string &text)
{
    std::cout << text << '\n';
}

// Calculate magnitude of each data point
std::vector<double> calculateMagnitude(
    const std::vector<double> &xValues,
    const std::vector<double> &yValues)
{
    std::vector<double> magnitudes;

    for (size_t i = 0; i < xValues.size(); i++)
    {
        double x = xValues[i];
        double y = yValues[i];

        double magnitude = std::sqrt(x * x + y * y);

        magnitudes.push_back(magnitude);
    }

    return magnitudes;
}

// Calculate chi-squared for fitted straight line
double calculateChiSquared(
    const std::vector<double> &xValues,
    const std::vector<double> &yValues,
    const std::vector<double> &yErrors,
    double m,
    double c)
{
    double chiSquared = 0.0;

    for (size_t i = 0; i < xValues.size(); i++)
    {
        // Calculate the expected y value
        double expected = m * xValues[i] + c;

        // Calculate the difference between observed and expected
        double residual = yValues[i] - expected;

        // Add the contribution from this data point
        chiSquared += (residual * residual) /
                      (yErrors[i] * yErrors[i]);
    }

    return chiSquared;
}

// Fit straight line and calculate goodness of fit
std::string leastSquares(
    const std::vector<double> &xValues,
    const std::vector<double> &yValues,
    const std::vector<double> &yErrors)
{
    size_t n = xValues.size();

    // Check that there are enough matching data points
    if (n < 3 || yValues.size() != n || yErrors.size() != n)
    {
        return "Error: insufficient or mismatched data.";
    }

    // Check that all uncertainties are positive
    for (size_t i = 0; i < n; i++)
    {
        if (yErrors[i] <= 0.0)
        {
            return "Error: uncertainties must be positive.";
        }
    }

    // Initialise summations
    double sumX = 0.0;
    double sumY = 0.0;
    double sumXX = 0.0;
    double sumXY = 0.0;

    // Calculate the summations
    for (size_t i = 0; i < n; i++)
    {
        double x = xValues[i];
        double y = yValues[i];

        sumX += x;
        sumY += y;
        sumXX += x * x;
        sumXY += x * y;
    }

    // Calculate common denominator
    double denominator = n * sumXX - sumX * sumX;

    // Prevent division by zero
    if (denominator == 0.0)
    {
        return "Error: cannot calculate a straight line fit.";
    }

    // Calculate gradient and intercept
    double m = (n * sumXY - sumX * sumY) / denominator;

    double c = (sumXX * sumY - sumX * sumXY) / denominator;

    // Calculate chi-squared
    double chiSquared =
        calculateChiSquared(xValues, yValues, yErrors, m, c);

    // Calculate degrees of freedom and reduced chi-squared
    size_t degreesOfFreedom = n - 2;

    double reducedChiSquared = chiSquared / degreesOfFreedom;

    // Construct results as a string
    std::ostringstream equation;

    equation << "y = " << m << "x";

    if (c >= 0)
    {
        equation << " + " << c;
    }
    else
    {
        equation << " - " << -c;
    }

    equation << "\n\n";

    equation << std::left << std::setw(23)
             << "Chi-squared:" << chiSquared << '\n';

    equation << std::left << std::setw(23)
             << "Degrees of freedom:" << degreesOfFreedom << '\n';

    equation << std::left << std::setw(23)
             << "Reduced chi-squared:" << reducedChiSquared;

    return equation.str();
}

// Calculate a power using recursion
double recursivePower(double x, int exponent)
{
    // Base case
    if (exponent == 0)
    {
        return 1.0;
    }

    // Handle negative exponents
    if (exponent < 0)
    {
        return recursivePower(x, exponent + 1) / x;
    }

    // Recursive case
    return x * recursivePower(x, exponent - 1);
}

// Recursively process each data point
void calculatePowersRecursive(
    const std::vector<double> &xValues,
    const std::vector<double> &yValues,
    std::vector<double> &results,
    size_t index)
{
    // Base case: all data points have been processed
    if (index == xValues.size())
    {
        return;
    }

    // Round y to nearest integer
    int exponent = static_cast<int>(std::round(yValues[index]));

    // Calculate and store x raised to rounded y
    double result = recursivePower(xValues[index], exponent);

    results.push_back(result);

    // Move to next data point using recursion
    calculatePowersRecursive(
        xValues, yValues, results, index + 1);
}

// Calculate powers for entire dataset
std::vector<double> calculatePowers(
    const std::vector<double> &xValues,
    const std::vector<double> &yValues)
{
    std::vector<double> results;

    calculatePowersRecursive(xValues, yValues, results, 0);

    return results;
}

// Save N coordinate pairs to a file
void saveData(const std::string &filename,
              const std::vector<double> &xValues,
              const std::vector<double> &yValues,
              int N)
{
    // Apply same conditions as printData()
    if (N <= 0 || xValues.empty())
    {
        return;
    }

    if (static_cast<size_t>(N) > xValues.size())
    {
        N = 5;

        if (xValues.size() < 5)
        {
            N = xValues.size();
        }
    }

    // Open output file
    std::ofstream outputFile(filename);

    if (!outputFile)
    {
        std::cerr << "Error: could not create "
                  << filename << '\n';
        return;
    }

    // Write column headings
    outputFile << "x,y\n";

    // Write requested coordinate pairs
    for (int i = 0; i < N; i++)
    {
        outputFile << xValues[i] << ","
                   << yValues[i] << '\n';
    }

    outputFile.close();

    std::cout << "Results saved to " << filename << '\n';
}

// Save vector of numerical results to a file
void saveData(const std::string &filename,
              const std::vector<double> &values)
{
    std::ofstream outputFile(filename);

    if (!outputFile)
    {
        std::cerr << "Error: could not create "
                  << filename << '\n';
        return;
    }

    for (size_t i = 0; i < values.size(); i++)
    {
        outputFile << values[i] << '\n';
    }

    outputFile.close();

    std::cout << "Results saved to " << filename << '\n';
}

// Save string to a file
void saveData(const std::string &filename,
              const std::string &text)
{
    std::ofstream outputFile(filename);

    if (!outputFile)
    {
        std::cerr << "Error: could not create "
                  << filename << '\n';
        return;
    }

    outputFile << text << '\n';

    outputFile.close();

    std::cout << "Results saved to " << filename << '\n';
}

// Clear contents of an output file
void clearFile(const std::string &filename)
{
    std::ofstream outputFile(filename, std::ios::trunc);

    if (!outputFile)
    {
        std::cout << std::left << std::setw(30)
                  << filename << "- Unable to clear\n";
        return;
    }

    outputFile.close();

    std::cout << std::left << std::setw(30)
              << filename << "- Cleared\n";
}