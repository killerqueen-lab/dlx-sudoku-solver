#include "Test.hpp"
#include "../src/dlx/DLXMatrix.hpp"
#include "../src/nqueens/NQueensSolver.hpp"
#include "../src/sudoku/SudokuSolver.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

namespace {
void require(bool condition, const string& message) {
    if (!condition) {
        throw runtime_error(message);
    }
}

void testCoreDLX() {
    DLXMatrix matrix(7);
    matrix.addRow(1, {2, 4, 5});
    matrix.addRow(2, {0, 3, 6});
    matrix.addRow(3, {1, 2, 5});
    matrix.addRow(4, {0, 3});
    matrix.addRow(5, {1, 6});
    matrix.addRow(6, {3, 4, 6});

    const vector<vector<int>> solutions = matrix.solve(0);
    require(solutions.size() == 1, "Knuth 6x7 exact-cover matrix should have one solution.");
    vector<int> rowIDs = solutions.front();
    sort(rowIDs.begin(), rowIDs.end());
    require(rowIDs == vector<int>({1, 4, 5}),
        "Knuth 6x7 exact-cover solution should be {R1, R4, R5}.");
}

void testSudoku() {
    SudokuSolver solver;
    SudokuBoard parsed{};
    require(SudokuSolver::parse(string(81, '.'), parsed),
        "An 81-character dotted empty board should be accepted.");

    const string puzzle =
        "530070000"
        "600195000"
        "098000060"
        "800060003"
        "400803001"
        "700020006"
        "060000280"
        "000419005"
        "000080079";
    const SudokuResult result = solver.solve(puzzle, 2);
    require(result.validInput, "Known Sudoku puzzle should be accepted.");
    require(result.solutionsFound == 1 && result.isUnique,
        "Known Sudoku puzzle should have one solution and be unique.");
    require(SudokuSolver::isValidSolution(result.solutions.front()),
        "Decoded Sudoku solution should satisfy all constraints.");

    const SudokuResult duplicate = solver.solve(
        "550000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000");
    require(!duplicate.validInput && !duplicate.error.empty(),
        "Duplicate Sudoku clues should be rejected before solving.");

    const SudokuResult invalidCharacter = solver.solve(
        "x00000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000");
    require(!invalidCharacter.validInput, "Invalid Sudoku characters should be rejected.");

    const SudokuResult wrongLength = solver.solve("123");
    require(!wrongLength.validInput && !wrongLength.error.empty(),
        "Sudoku input with the wrong length should be rejected.");
}

void testNQueens() {
    NQueensSolver solver;
    const NQueensResult oneQueen = solver.solve(1);
    require(oneQueen.solutionsFound == 1 &&
        oneQueen.sampleColumnsByRow == vector<int>({0}),
        "N=1 should have one solution in its only column.");

    const NQueensResult fourQueens = solver.solve(4);
    require(fourQueens.solutionsFound == 2, "N=4 should have two N-Queens solutions.");
    require(fourQueens.sampleColumnsByRow.size() == 4,
        "N=4 should include a sample placement.");

    const NQueensResult threeQueens = solver.solve(3);
    require(threeQueens.solutionsFound == 0 && threeQueens.sampleColumnsByRow.empty(),
        "N=3 should have no N-Queens solutions.");
}

void benchmarkSudoku() {
    const vector<pair<string, string>> puzzles = {
        {"Easy", "530070000600195000098000060800060003400803001700020006060000280000419005000080079"},
        {"Medium", "000260701680070090190004500820100040004602900050003028009300074040050036703018000"},
        {"Hard", "000000000000003085001020000000507000004000100090000000500000073002010000000040009"},
        {"Expert", "000000010400000000020000000000050407008000300001090000300400200050100000000806000"},
        {"AI Escargot", "100007090030020008009600500005300900010080002600004000300000010040000007007000300"},
        {"Multiple solutions", "000000000000000000000000000000000000000000000000000000000000000000000000000000000"},
        {"Sparse A", "000000000672195348198342567859761423426853791000000000961537284287419635345286179"},
        {"Sparse B", "534078910670195308108342067059760423426803791713024850960537204207419035045280179"}
    };
    const SudokuSolver solver;

    cout << "\nSudoku benchmarks (uniqueness check, maxSolutions=2)\n";
    for (const auto& puzzle : puzzles) {
        const SudokuResult result = solver.solve(puzzle.second, 2);
        require(result.validInput, puzzle.first + " benchmark input is invalid: " + result.error);
        require(result.solutionsFound > 0, puzzle.first + " benchmark puzzle has no solution.");
        if (puzzle.first == "Sparse A" || puzzle.first == "Sparse B") {
            require(result.solutionsFound == 1 && result.isUnique,
                puzzle.first + " benchmark puzzle should have one solution.");
        }
        cout << "  " << puzzle.first << ": ";
        cout << result.solutionsFound << " solution(s), "
             << result.elapsedMicroseconds << " us, "
             << result.stats.guesses << " guesses, "
             << result.stats.backtracks << " backtracks";
        if (result.solutionsFound == 2) {
            cout << " (multiple)";
        } else if (result.isUnique) {
            cout << " (unique)";
        } else if (result.solutionsFound == 0) {
            cout << " (no solution)";
        } else {
            cout << " (at least one solution)";
        }
        cout << '\n';
    }

    const string conflictingPuzzle =
        "550000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000"
        "000000000";
    const SudokuResult conflicting = solver.solve(conflictingPuzzle, 2);
    require(!conflicting.validInput && conflicting.solutionsFound == 0 &&
        !conflicting.error.empty(),
        "Conflicting Sudoku clues should be rejected before search.");
    cout << "  Conflicting clues: rejected before search (" << conflicting.error << ")\n";
}

void benchmarkNQueens() {
    const NQueensSolver solver;
    cout << "\nN-Queens benchmarks\n";
    const vector<pair<int, size_t>> expectedCounts = {
        {4, 2}, {8, 92}, {10, 724}, {12, 14200}, {14, 365596},
        {16, 14772512}
    };
    for (const auto& expected : expectedCounts) {
        const int size = expected.first;
        const NQueensResult result = solver.solve(size);
        require(result.solutionsFound == expected.second,
            "Unexpected N-Queens solution count for N=" + to_string(size) + ".");
        cout << "  N=" << size << ": " << result.solutionsFound
             << " solution(s), " << result.elapsedMicroseconds << " us\n";
        if (size == 8 && !result.sampleColumnsByRow.empty()) {
            cout << "  One N=8 solution (column for each row): ";
            for (int column : result.sampleColumnsByRow) {
                cout << column + 1 << ' ';
            }
            cout << '\n';
        }
    }
}

void benchmarkNQueens18() {
    const NQueensSolver solver;
    const NQueensResult result = solver.solve(18);
    require(result.solutionsFound == 666090624,
        "Unexpected N-Queens solution count for N=18.");
    cout << "  N=18: " << result.solutionsFound
         << " solution(s), " << result.elapsedMicroseconds << " us\n";
}
}

void runUnitTests() {
    testCoreDLX();
    testSudoku();
    testNQueens();
    cout << "All unit tests passed.\n";
}

void runBenchmarks(bool includeNQueens18) {
    benchmarkSudoku();
    benchmarkNQueens();
    if (includeNQueens18) {
        cout << "\nExtended N-Queens benchmark\n";
        benchmarkNQueens18();
    }
}
