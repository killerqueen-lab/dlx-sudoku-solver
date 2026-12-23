#include "NQueensSolver.hpp"
#include <chrono>
#include <limits>
#include <stdexcept>

using namespace std;

NQueensResult NQueensSolver::solve(int boardSize) const {
    if (boardSize <= 0) {
        throw invalid_argument("N-Queens board size must be positive.");
    }

    const long long size = boardSize;
    const long long columnCount = 6 * size - 2;
    const long long rowCount = size * size;
    if (columnCount > numeric_limits<int>::max() ||
        rowCount > numeric_limits<int>::max()) {
        throw length_error("N-Queens board size exceeds DLX row or column ID limits.");
    }

    const auto start = chrono::steady_clock::now();
    const int primaryColumnCount = 2 * boardSize;
    DLXMatrix matrix(static_cast<int>(columnCount), primaryColumnCount);

    for (int row = 0; row < boardSize; ++row) {
        for (int column = 0; column < boardSize; ++column) {
            const int mainDiagonal = row - column + boardSize - 1;
            const int antiDiagonal = row + column;
            matrix.addRow(row * boardSize + column, {
                row,
                boardSize + column,
                primaryColumnCount + mainDiagonal,
                primaryColumnCount + (2 * boardSize - 1) + antiDiagonal
            });
        }
    }

    const vector<vector<int>> solutions = matrix.solve(0);
    NQueensResult result;
    result.boardSize = boardSize;
    result.solutionsFound = solutions.size();
    result.stats = matrix.getStats();
    if (!solutions.empty()) {
        result.sampleColumnsByRow.assign(boardSize, -1);
        for (int rowID : solutions.front()) {
            const int row = rowID / boardSize;
            const int column = rowID % boardSize;
            result.sampleColumnsByRow[row] = column;
        }
    }
    result.elapsedMicroseconds = chrono::duration_cast<chrono::microseconds>(
        chrono::steady_clock::now() - start).count();
    return result;
}
