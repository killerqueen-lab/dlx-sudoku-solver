#include "SudokuSolver.hpp"
#include <chrono>
#include <stdexcept>

using namespace std;

namespace {
bool hasNoDuplicates(const SudokuBoard& board) {
    bool rows[9][10] = {};
    bool columns[9][10] = {};
    bool boxes[9][10] = {};

    for (int row = 0; row < 9; ++row) {
        for (int column = 0; column < 9; ++column) {
            const int value = board[row][column];
            if (value == 0) {
                continue;
            }
            if (value < 1 || value > 9) {
                return false;
            }

            const int box = (row / 3) * 3 + column / 3;
            if (rows[row][value] || columns[column][value] || boxes[box][value]) {
                return false;
            }
            rows[row][value] = true;
            columns[column][value] = true;
            boxes[box][value] = true;
        }
    }
    return true;
}

int encodeRowID(int row, int column, int digit) {
    return (row * 9 + column) * 9 + digit - 1;
}
}

bool SudokuSolver::parse(const string& input, SudokuBoard& board, string* error) {
    if (input.size() != 81) {
        if (error) {
            *error = "Sudoku input must contain exactly 81 characters.";
        }
        return false;
    }

    SudokuBoard parsed{};
    for (size_t index = 0; index < input.size(); ++index) {
        const char value = input[index];
        if (value == '.' || value == '0') {
            parsed[index / 9][index % 9] = 0;
        } else if (value >= '1' && value <= '9') {
            parsed[index / 9][index % 9] = value - '0';
        } else {
            if (error) {
                *error = "Sudoku input may contain only '.', '0', and digits 1-9.";
            }
            return false;
        }
    }

    if (!hasNoDuplicates(parsed)) {
        if (error) {
            *error = "Sudoku clues contain a duplicate in a row, column, or 3x3 box.";
        }
        return false;
    }

    board = parsed;
    if (error) {
        error->clear();
    }
    return true;
}

bool SudokuSolver::isValidSolution(const SudokuBoard& board) {
    if (!hasNoDuplicates(board)) {
        return false;
    }
    for (const auto& row : board) {
        for (int value : row) {
            if (value < 1 || value > 9) {
                return false;
            }
        }
    }
    return true;
}

void SudokuSolver::printBoard(const SudokuBoard& board, ostream& output) {
    for (int row = 0; row < 9; ++row) {
        if (row % 3 == 0) {
            output << "+-------+-------+-------+\n";
        }
        for (int column = 0; column < 9; ++column) {
            if (column % 3 == 0) {
                output << "| ";
            }
            output << (board[row][column] == 0 ? '.' : '0' + board[row][column]) << ' ';
        }
        output << "|\n";
    }
    output << "+-------+-------+-------+\n";
}

SudokuResult SudokuSolver::solve(const string& input, int maxSolutions) const {
    if (maxSolutions < 0) {
        throw invalid_argument("maxSolutions must be zero (unlimited) or positive.");
    }

    SudokuResult result;
    SudokuBoard clues{};
    if (!parse(input, clues, &result.error)) {
        return result;
    }
    result.validInput = true;
    result.uniquenessChecked = maxSolutions == 2;

    const auto start = chrono::steady_clock::now();
    DLXMatrix matrix(324);

    for (int row = 0; row < 9; ++row) {
        for (int column = 0; column < 9; ++column) {
            for (int digit = 1; digit <= 9; ++digit) {
                if (clues[row][column] != 0 && clues[row][column] != digit) {
                    continue;
                }

                const int box = (row / 3) * 3 + column / 3;
                matrix.addRow(encodeRowID(row, column, digit), {
                    row * 9 + column,
                    81 + row * 9 + digit - 1,
                    162 + column * 9 + digit - 1,
                    243 + box * 9 + digit - 1
                });
            }
        }
    }

    const vector<vector<int>> rowSolutions = matrix.solve(maxSolutions);
    result.stats = matrix.getStats();
    result.solutions.reserve(rowSolutions.size());
    for (const vector<int>& rowIDs : rowSolutions) {
        SudokuBoard solution{};
        for (int rowID : rowIDs) {
            const int cell = rowID / 9;
            const int row = cell / 9;
            const int column = cell % 9;
            solution[row][column] = rowID % 9 + 1;
        }

        if (!isValidSolution(solution)) {
            throw logic_error("DLX returned an invalid Sudoku solution.");
        }
        for (int row = 0; row < 9; ++row) {
            for (int column = 0; column < 9; ++column) {
                if (clues[row][column] != 0 && clues[row][column] != solution[row][column]) {
                    throw logic_error("DLX solution does not preserve the Sudoku clues.");
                }
            }
        }
        result.solutions.push_back(solution);
    }

    result.solutionsFound = result.solutions.size();
    result.isUnique = result.uniquenessChecked && result.solutionsFound == 1;
    result.elapsedMicroseconds = chrono::duration_cast<chrono::microseconds>(
        chrono::steady_clock::now() - start).count();
    return result;
}
