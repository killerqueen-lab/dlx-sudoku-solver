# DLX Exact Cover Solvers

C++17 implementation of Algorithm X with Dancing Links, plus Sudoku 9x9 and
N-Queens examples.

[GitHub repository](https://github.com/killerqueen-lab/dlx-sudoku-solver)

[Week 1 project report](docs/report_week1.md)

[Week 2 project report](docs/report_week2.md)

[AI usage log](docs/ai_usage_log.md)

## Build and run (Visual Studio / MSVC)

Open the repository in VS Code and run **C/C++: build DLX Sudoku Solver**
(`Ctrl+Shift+B`). The executable and compiler object files are written to
`build\`. Run `build\dlx_sudoku.exe` to execute the unit tests and benchmarks.

The benchmark covers six solvable Sudoku inputs, including AI Escargot, plus
a contradictory-clues input, and N-Queens for N = 4, 8, 10, 12, and 14.
Sudoku uniqueness is checked by stopping after two solutions; N-Queens prints
the total count and one N=8 placement.

## Solver APIs

- `SudokuSolver::solve(input, maxSolutions)` accepts an 81-character puzzle
  (`.` or `0` for an empty cell) and returns decoded solutions, validation
  status, uniqueness information, elapsed time, and DLX statistics.
- `NQueensSolver::solve(N)` returns the total number of placements, one
  placement as a column index for each row, elapsed time, and DLX statistics.