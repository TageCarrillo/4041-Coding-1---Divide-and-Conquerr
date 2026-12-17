#include <iostream>
#include <chrono>
#include "DAndCMatrices.h"

int main() {
    DAndCMatrices matrixA = DAndCMatrices({{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}});
    DAndCMatrices matrixB = DAndCMatrices({{17, 18, 19, 20}, {21, 22, 23, 24}, {25, 26, 27, 28}, {29, 30, 31, 32}});

    std::cout << "Strassen Algorithm Time: ";

    auto start = std::chrono::high_resolution_clock::now();

    matrixA.StrassenAlgorithm(matrixB);

    auto end = std::chrono::high_resolution_clock::now();

    std::cout << std::chrono::duration_cast<std::chrono::microseconds>(end-start).count() << " microseconds" << std::endl << "Class Algorithm Time: ";

    start = std::chrono::high_resolution_clock::now();

    matrixA.ClassAlgorithm(matrixB);

    end = std::chrono::high_resolution_clock::now();

    std::cout << std::chrono::duration_cast<std::chrono::microseconds>(end-start).count() << " microseconds" << std::endl;

    std::vector<std::vector<int>> temp(512, std::vector<int>(512));
    DAndCMatrices zeroes = DAndCMatrices(temp);
    DAndCMatrices matrixC = zeroes.randomMatrix();
    DAndCMatrices matrixD = zeroes.randomMatrix();

    std::cout << "Strassen Algorithm Time: ";

    start = std::chrono::high_resolution_clock::now();

    matrixC.StrassenAlgorithm(matrixD);

    end = std::chrono::high_resolution_clock::now();

    std::cout << std::chrono::duration_cast<std::chrono::microseconds>(end-start).count() << " microseconds" << std::endl << "Class Algorithm Time: ";

    start = std::chrono::high_resolution_clock::now();

    matrixC.ClassAlgorithm(matrixD);

    end = std::chrono::high_resolution_clock::now();

    std::cout << std::chrono::duration_cast<std::chrono::microseconds>(end-start).count() << " microseconds" << std::endl;

}