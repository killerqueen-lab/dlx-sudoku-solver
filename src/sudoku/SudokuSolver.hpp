#pragma once

#include "../dlx/DLXMatrix.hpp"
#include <array>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

using SudokuBoard = array<array<int, 9>, 9>;

struct SudokuResult {
    bool validInput = false;
    string error;
    vector<SudokuBoard> solutions;
    size_t solutionsFound = 0;
    bool uniquenessChecked = false;
    bool isUnique = false;
    long long elapsedMicroseconds = 0;
    SolveStats stats;

    double elapsedMilliseconds() const {
        return elapsedMicroseconds / 1000.0;
    }
};

class SudokuSolver {
public:
    static bool parse(const string& input, SudokuBoard& board, string* error = nullptr);
    static bool isValidSolution(const SudokuBoard& board);
    static void printBoard(const SudokuBoard& board, ostream& output = cout);

    SudokuResult solve(const string& input, int maxSolutions = 1) const;
};
