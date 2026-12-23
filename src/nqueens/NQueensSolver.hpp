#pragma once

#include "../dlx/DLXMatrix.hpp"
#include <vector>

using namespace std;

struct NQueensResult {
    int boardSize = 0;
    size_t solutionsFound = 0;
    vector<int> sampleColumnsByRow;
    long long elapsedMicroseconds = 0;
    SolveStats stats;

    double elapsedMilliseconds() const {
        return elapsedMicroseconds / 1000.0;
    }
};

class NQueensSolver {
public:
    NQueensResult solve(int boardSize) const;
};
