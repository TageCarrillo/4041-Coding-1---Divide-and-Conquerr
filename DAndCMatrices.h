#ifndef DAndCMatrices_H
#define DAndCMatrices_H

#include <vector>

class DAndCMatrices {
public:
    DAndCMatrices(const std::vector<std::vector<int>>& matri);
    DAndCMatrices StrassenAlgorithm(const DAndCMatrices& matriA, const DAndCMatrices& matriB);
    DAndCMatrices ClassAlgorithm(const DAndCMatrices& matriA, const DAndCMatrices& matriB);

private:
    std::vector<std::vector<int>> matrix;
};
#endif