#include <iostream>
#include <chrono>
#include "DAndCMatrices.h"

template <typename Func>
int benchmark(Func function) {
    return 0;
}

int main() {
    DAndCMatrices matrixA = DAndCMatrices({{1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}, {13, 14, 15, 16}});
    DAndCMatrices matrixB = DAndCMatrices({{17, 18, 19, 20}, {21, 22, 23, 24}, {25, 26, 27, 28}, {29, 30, 31, 32}});
    std::cout << "Strassen Algorithm Time :";

    std::cout << std::endl << "Class Algorithm Time:";

    std::cout << std::endl;
}