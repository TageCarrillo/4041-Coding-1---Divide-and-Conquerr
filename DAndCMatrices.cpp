#include "DAndCMatrices.h"

DAndCMatrices::DAndCMatrices(const std::vector<std::vector<int>>& matri) {
        matrix = matri;
    }

DAndCMatrices DAndCMatrices::addMatrices(const DAndCMatrices& matrixB) {
    std::vector<std::vector<int>> zeroes(matrix.size(), std::vector<int>(matrix.size()));
    for (int i = 0; i < matrix.size(); ++i) {
        for (int j = 0; j < matrix.size(); ++j) {
            zeroes[i][j] = matrix[i][j] + matrixB.matrix[i][j];
        }
    }
    return DAndCMatrices(zeroes);
}

DAndCMatrices DAndCMatrices::subtractMatrices(const DAndCMatrices& matrixB) {
    std::vector<std::vector<int>> zeroes(matrix.size(), std::vector<int>(matrix.size()));
    for (int i = 0; i < matrix.size(); ++i) {
        for (int j = 0; j < matrix.size(); ++j) {
            zeroes[i][j] = matrix[i][j] - matrixB.matrix[i][j];
        }
    }
    return DAndCMatrices(zeroes);
}

DAndCMatrices DAndCMatrices::quarterMatrices(int row, int col, int size) const{
    std::vector<std::vector<int>> zeroes(size, std::vector<int>(size));
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            zeroes[i][j] = matrix[row + i][col + j];
        }
    }
    return DAndCMatrices(zeroes);
}

void DAndCMatrices::placeQuarter(const DAndCMatrices& matrixB, int row, int col, int size) {
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            matrix[row + i][col + j] = matrixB.matrix[i][j];
        }
    }
}

DAndCMatrices DAndCMatrices::StrassenAlgorithm(const DAndCMatrices& matriB) {
        if (matrix.size() <= 64) {
            // std::vector<std::vector<int>> mult = {{matrix[0][0] * matriB.matrix[0][0]}};
            // return DAndCMatrices(mult);
            return ClassAlgorithm(matriB);
        }
        const int halfSize = matrix.size() / 2;

        DAndCMatrices A11 = quarterMatrices(0, 0, halfSize);
        DAndCMatrices A12 = quarterMatrices(0, halfSize, halfSize);
        DAndCMatrices A21 = quarterMatrices(halfSize, 0, halfSize);
        DAndCMatrices A22 = quarterMatrices(halfSize, halfSize, halfSize);
        DAndCMatrices B11 = matriB.quarterMatrices(0, 0, halfSize);
        DAndCMatrices B12 = matriB.quarterMatrices(0, halfSize, halfSize);
        DAndCMatrices B21 = matriB.quarterMatrices(halfSize, 0, halfSize);
        DAndCMatrices B22 = matriB.quarterMatrices(halfSize, halfSize, halfSize);

        DAndCMatrices M1 = (A11.addMatrices(A22)).StrassenAlgorithm(B11.addMatrices(B22));
        DAndCMatrices M2 = (A21.addMatrices(A22)).StrassenAlgorithm(B11);
        DAndCMatrices M3 = A11.StrassenAlgorithm(B12.subtractMatrices(B22));
        DAndCMatrices M4 = A22.StrassenAlgorithm(B21.subtractMatrices(B11));
        DAndCMatrices M5 = (A11.addMatrices(A12)).StrassenAlgorithm(B22);
        DAndCMatrices M6 = (A21.subtractMatrices(A11)).StrassenAlgorithm(B11.addMatrices(B12));
        DAndCMatrices M7 = (A12.subtractMatrices(A22)).StrassenAlgorithm(B21.addMatrices(B22));

        std::vector<std::vector<int>> temp(matrix.size(), std::vector<int>(matrix.size()));
        DAndCMatrices zeroes = DAndCMatrices(temp);
        zeroes.placeQuarter(M1.addMatrices(M4.addMatrices(M7.subtractMatrices(M5))), 0, 0, halfSize);
        zeroes.placeQuarter(M3.addMatrices(M5), 0, halfSize, halfSize);
        zeroes.placeQuarter(M2.addMatrices(M4), halfSize, 0, halfSize);
        zeroes.placeQuarter(M1.addMatrices(M3.addMatrices(M6.subtractMatrices(M2))), halfSize, halfSize, halfSize);
        return zeroes;
    }

DAndCMatrices DAndCMatrices::ClassAlgorithm(const DAndCMatrices& matrixB) {
        std::vector<std::vector<int>> zeroes(matrix.size(), std::vector<int>(matrix.size()));
        const int size = matrix.size();
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                for (int k = 0; k < size; ++k) {
                    zeroes[i][j] += matrix[i][k] * matrixB.matrix[k][j];
                }
            }
        }
        return DAndCMatrices(zeroes);
    }

void DAndCMatrices::printMatrix() {
    const int size = matrix.size();
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            std::cout << std::setw(5) << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

DAndCMatrices DAndCMatrices::randomMatrix() {
    std::random_device random;
    std::mt19937 gen(random());
    std::uniform_int_distribution<> distrib(1, 32);
    const int size = matrix.size();
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            matrix[i][j] = distrib(gen);
        }
    }
    return DAndCMatrices(matrix);
}
