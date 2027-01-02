# Week 4 Final Report: DLX Sudoku and N-Queens Solver

**GitHub repository:** [killerqueen-lab/dlx-sudoku-solver](https://github.com/killerqueen-lab/dlx-sudoku-solver)

**Date:** 2027-01-02

## Project outcome

Completed the project requirements and the requested additions made over four
weeks. The C++17 program applies Algorithm X with Dancing Links (DLX) to solve
Sudoku and N-Queens. The final benchmark suite covers eight solvable Sudoku
inputs, a contradictory-clues input, and N-Queens boards through N=16, with
N=18 available as an optional exhaustive run.

## Work and requirements by week

### Week 1 — Original project requirements (45 hours)

- Implemented the sparse DLX exact-cover structure and Algorithm X search,
  including reversible cover/uncover operations and the minimum-column
  heuristic.
- Built the Sudoku solver with input validation, solution decoding, and a
  two-solution cap for checking uniqueness.
- Reused the DLX engine for N-Queens with primary row/column constraints and
  secondary diagonal constraints.
- Completed the required tests, Sudoku and N-Queens benchmarks, edge-case
  coverage, Knuth exact-cover hand trace, complexity discussion, and
  build/run documentation.

### Week 2 — Additional requested work (7 hours)

- Added a contradictory Sudoku input and verified it is rejected before
  search; extended the N-Queens benchmark to N=14.
- Added MSVC `/W4` to the VS Code build task and recorded the AI-assisted
  work in the usage log.
- Documented the supplied run output, including 365,596 solutions for N=14.

### Week 3 — Expanded benchmarks and reproducibility (3 hours)

- Added the Sparse A and Sparse B Sudoku benchmark inputs; both have exactly
  one solution under the existing two-solution uniqueness check.
- Extended N-Queens coverage to N=16 and added optional exhaustive N=18.
- Changed N-Queens counting to retain only one sample placement instead of
  storing every solution.
- Added a PowerShell benchmark runner that saves complete, timestamped
  output. The recorded extended run includes N=16 and N=18 results.

### Week 4 — Final program check and report (3 hours)

- **Planned final check:** review the complete program end to end, including
  the build, unit tests, and benchmark cases.
- Added the Copilot Fusion session to the AI usage log, identifying the tool
  by its exact name and recording its work on the two Sudoku benchmark inputs.
- Consolidated the four-week requirements, completed work, validation
  evidence, total hours, and final status in this report.

## Final benchmark evidence

The recorded extended benchmark run completed successfully on 2026-12-31.
All unit tests passed; both Sparse Sudoku inputs were unique. N-Queens returned
the expected counts below:

| N | Solutions | Time (us) |
|---:|---:|---:|
| 4 | 2 | 18 |
| 8 | 92 | 206 |
| 10 | 724 | 2,406 |
| 12 | 14,200 | 49,463 |
| 14 | 365,596 | 1,335,697 |
| 16 | 14,772,512 | 68,723,847 |
| 18 (optional) | 666,090,624 | 3,177,767,336 |

The full output is saved at
[`tests/results/benchmark_20261231_214906.txt`](../tests/results/benchmark_20261231_214906.txt).
The benchmark inputs and measurements are summarized in
[`tests/benchmarks.md`](../tests/benchmarks.md).

## Time spent

| Week | Hours |
|---:|---:|
| 1 | 45 |
| 2 | 7 |
| 3 | 3 |
| 4 | 3 |
| **Total** | **58** |

## AI assistance

The AI-assisted work is documented in
[`docs/ai_usage_log.md`](ai_usage_log.md). The log identifies the earlier
Copilot SDK session and the Copilot Fusion session, including the tools and
work recorded for each.

## Plan for next week

No further project work is planned for next week. The project requirements,
requested additions, benchmark report, and AI usage record are complete;
this is the final weekly report.

## Validation and references

- The recorded MSVC C++17 build with `/W4` completed without warnings.
- The PowerShell benchmark runner passed syntax validation.
- The recorded `tests/run_benchmarks.ps1 -IncludeN18` run passed all unit tests
  and confirmed the expected N=16 and N=18 counts.
- [`Week 1 report`](report_week1.md), [`Week 2 report`](report_week2.md), and
  [`Week 3 report`](report_week3.md) contain the detailed implementation and
  evidence for their respective stages.
