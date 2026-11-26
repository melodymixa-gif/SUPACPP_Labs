// SUPA C++ Assignment 1
// Author: M. De Santi (UWS)
// Date: 26/11/2026
//
// This is the CustomFunctions header file

#pragma once

#include <string>
#include <vector>

bool readData(const std::string &filename,
              std::vector<double> &xValues,
              std::vector<double> &yValues);

void printData(const std::vector<double> &xValues,
               const std::vector<double> &yValues,
               int N);

void printData(const std::vector<double> &values);

void printData(const std::string &text);

std::vector<double> calculateMagnitude(
    const std::vector<double> &xValues,
    const std::vector<double> &yValues);

double calculateChiSquared(
    const std::vector<double> &xValues,
    const std::vector<double> &yValues,
    const std::vector<double> &yErrors,
    double m,
    double c);

std::string leastSquares(
    const std::vector<double> &xValues,
    const std::vector<double> &yValues,
    const std::vector<double> &yErrors);

double recursivePower(double x, int exponent);

std::vector<double> calculatePowers(
    const std::vector<double> &xValues,
    const std::vector<double> &yValues);

// Functions for saving results to files and clearing those files

void saveData(const std::string &filename,
              const std::vector<double> &xValues,
              const std::vector<double> &yValues,
              int N);

void saveData(const std::string &filename,
              const std::vector<double> &values);

void saveData(const std::string &filename,
              const std::string &text);

void clearFile(const std::string &filename);
