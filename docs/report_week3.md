# Week 3 Report: Expanded Sudoku and N-Queens Benchmarks

**GitHub repository:** [killerqueen-lab/dlx-sudoku-solver](https://github.com/killerqueen-lab/dlx-sudoku-solver)

**Date:** 2026-12-31

## Reported work

### Expanded benchmarks

- Added two Sudoku benchmark inputs. Both are checked for exactly one solution;
  the existing two-solution cap continues to distinguish unique puzzles from
  puzzles with multiple solutions.
- Extended N-Queens benchmark coverage to N=16, with an expected count of
  14,772,512 solutions.
- Added N=18 as an optional exhaustive benchmark with an expected count of
  666,090,624 solutions. It is opt-in because exhaustive search can take a
  substantial amount of time.
- Changed the N-Queens path to count solutions while retaining only one sample
  placement, avoiding storage of every solution in memory.

### Reproducible run output

- Added [`tests/run_benchmarks.ps1`](../tests/run_benchmarks.ps1), which runs the
  built program, displays its output, and saves the complete output to a
  timestamped UTF-8 text file under `tests/results/`.
- To include N=18, run the script with `-IncludeN18`. The resulting text file
  can be reviewed and committed through GitHub Desktop.
- Ran the extended suite successfully on 2026-12-31. The complete output,
  including N=18, is saved at
  [`tests/results/benchmark_20261231_214906.txt`](../tests/results/benchmark_20261231_214906.txt).
- Both new Sudoku inputs were unique. N=16 returned 14,772,512 solutions in
  68,723,847 us. N=18 returned 666,090,624 solutions in 3,177,767,336 us
  (about 52 minutes 58 seconds).

## Files updated

- [`src/dlx/DLXMatrix.hpp`](../src/dlx/DLXMatrix.hpp) and
  [`src/dlx/DLXMatrix.cpp`](../src/dlx/DLXMatrix.cpp): count-only solution
  summary that retains only the first solution.
- [`src/nqueens/NQueensSolver.cpp`](../src/nqueens/NQueensSolver.cpp): use the
  count-only DLX summary.
- [`src/main.cpp`](../src/main.cpp), [`tests/Test.cpp`](../tests/Test.cpp), and
  [`tests/Test.hpp`](../tests/Test.hpp): add N=16 and optional N=18 benchmarks.
- [`tests/benchmarks.md`](../tests/benchmarks.md): document new cases and mark
  benchmark measurements.
- [`tests/results/benchmark_20261231_214906.txt`](../tests/results/benchmark_20261231_214906.txt):
  complete extended-suite output, including N=18.
- [`tests/run_benchmarks.ps1`](../tests/run_benchmarks.ps1): save complete
  timestamped output under `tests/results/`.
- [`README.md`](../README.md): document the benchmark runner, output location,
  optional N=18 run, and Week 3 report.

## Validation

- MSVC C++17 build with `/W4` completed without warnings.
- The PowerShell runner passed syntax validation.
- `tests/run_benchmarks.ps1 -IncludeN18` completed successfully; all unit tests
  and the N=16/N=18 expected counts were confirmed.
- `git diff --check` completed without whitespace errors.
