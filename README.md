# DLX Exact Cover Solvers

C++17 implementation of Algorithm X with Dancing Links, plus Sudoku 9x9 and
N-Queens examples.

[GitHub repository](https://github.com/killerqueen-lab/dlx-sudoku-solver)

[Week 1 project report](docs/report_week1.md)

[Week 2 project report](docs/report_week2.md)

[Week 3 project report](docs/report_week3.md)

[Week 4 final report](docs/report_week4.md)

[AI usage log](docs/ai_usage_log.md)

## Build and run (Visual Studio / MSVC)

Open the repository in VS Code and run **C/C++: build DLX Sudoku Solver**
(`Ctrl+Shift+B`). The executable and compiler object files are written to
`build\`. Run `tests\run_benchmarks.ps1` in PowerShell to execute the unit tests
and standard benchmarks while saving the complete output under `tests\results\`.
Pass `-IncludeN18` to include the longer N=18 exhaustive benchmark.

The benchmark covers eight solvable Sudoku inputs, including AI Escargot, plus
a contradictory-clues input, and N-Queens for N = 4, 8, 10, 12, 14, and 16.
N=18 is available as an optional extended benchmark. Sudoku uniqueness is
checked by stopping after two solutions; N-Queens prints the total count and
one N=8 placement.

## Solver APIs

- `SudokuSolver::solve(input, maxSolutions)` accepts an 81-character puzzle
  (`.` or `0` for an empty cell) and returns decoded solutions, validation
  status, uniqueness information, elapsed time, and DLX statistics.
- `NQueensSolver::solve(N)` returns the total number of placements, one
  placement as a column index for each row, elapsed time, and DLX statistics.