#ifndef DAndCMatrices_H
#define DAndCMatrices_H

#include <vector>
#include <iostream>
#include <iomanip>
#include <random>

class DAndCMatrices {
public:
    DAndCMatrices(const std::vector<std::vector<int>>& matri);
    DAndCMatrices addMatrices(const DAndCMatrices& matrixB);
    DAndCMatrices subtractMatrices(const DAndCMatrices& matrixB);
    DAndCMatrices quarterMatrices(int row, int col, int size) const;
    void placeQuarter(const DAndCMatrices& matrixB, int row, int col, int size);
    DAndCMatrices StrassenAlgorithm(const DAndCMatrices& matrixB);
    DAndCMatrices ClassAlgorithm(const DAndCMatrices& matrixB);
    void printMatrix();
    DAndCMatrices randomMatrix();

private:
    std::vector<std::vector<int>> matrix;
};
#endif