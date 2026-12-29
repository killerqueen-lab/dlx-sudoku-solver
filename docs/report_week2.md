# Week 2 Report: Experimental Evaluation and Project Updates

**GitHub repository:** [killerqueen-lab/dlx-sudoku-solver](https://github.com/killerqueen-lab/dlx-sudoku-solver)

**Date:** 2026-12-30


## Reported work

### Experimental evaluation

- Added a contradictory Sudoku benchmark input with duplicate `5` clues in
  the first row. The expected behavior is rejection during input validation,
  before exact-cover search; the benchmark checks that the input is invalid,
  has no solutions, and returns an error.
- Extended the N-Queens benchmark to N=14 and added the expected solution
  count of 365,596.
- **Run output received (2026-12-30):** The complete supplied output confirms
  rejection of the conflicting Sudoku clues and 365,596 solutions for N=14
  in 1,481,773 us. Updated timings for all cases are recorded in
  [`tests/benchmarks.md`](../tests/benchmarks.md).

### AI usage log

- Added the written disclosure at [`ai_usage_log.md`](ai_usage_log.md).
- The log summarizes the assistance, files inspected/changed, and the build
  limitation. Review it against any course-specific disclosure instructions
  before submission.

### Git configuration and build warnings

- Set the repository-local Git `user.email` to
  `25110073@student.hcmute.edu.vn`. This is local configuration and does not
  change the global Git identity.
- Added MSVC `/W4` to the VS Code build task in [`.vscode/tasks.json`](../.vscode/tasks.json).

## Files updated

- [`tests/Test.cpp`](../tests/Test.cpp): contradictory Sudoku case and N=14
  expected-count assertion.
- [`tests/benchmarks.md`](../tests/benchmarks.md): new input and N=14 result
  count and complete measured results from the supplied run.
- [`docs/ai_usage_log.md`](ai_usage_log.md): written AI usage record.
- [`docs/report_week1.md`](report_week1.md): links and status updated to reflect
  the expanded benchmark and the initial build limitation.
- [`.vscode/tasks.json`](../.vscode/tasks.json): `/W4` warning level.
- [`README.md`](../README.md): links to this report and the AI usage log, plus
  updated benchmark scope.

## Validation

- Parsed `.vscode/tasks.json` and confirmed that `/W4` is present.
- `git diff --check` completed without whitespace errors.
- The supplied benchmark output confirms the contradictory-input rejection
  and expected N=14 solution count.
