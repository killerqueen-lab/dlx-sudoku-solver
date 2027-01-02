# AI Usage Log

## Session records

- **Date:** 2026-12-30
- **Tool:** AI assistant using Copilot SDK in VS Code
- **User request:** Extend the experimental evaluation with contradictory
  Sudoku data and a larger N-Queens case, submit a written AI usage log, set
  the repository Git email to the address provided by the user, and add a
  warning flag to the repository build command.

## AI assistance

The assistant inspected the existing benchmark harness, solver input
validation, VS Code MSVC build task, README, benchmark notes, and project
report. It proposed adding a Sudoku input with duplicate clues as a rejected
benchmark case, extending the known-count N-Queens benchmark to N=14, adding
MSVC `/W4`, and documenting this AI-assisted work.

The assistant edited the benchmark harness and related documentation. The
repository-local Git email was updated as requested. A build was not possible
in this environment because no MSVC compiler (`cl.exe`) was installed; the
user subsequently supplied output from a local run confirming that the
contradictory Sudoku was rejected and N=14 had 365,596 solutions in
1,481,773 microseconds.

## Human review

The student should review the implementation, experimental output, and this
log before submission, and follow any course-specific requirements for
disclosing AI assistance or submitting the log.

## Copilot Fusion session

- **Date:** 2027-01-02
- **Tool:** Copilot Fusion
- **Work performed:** Added the Sparse A and Sparse B Sudoku benchmark inputs
  and checked each for a unique solution using the existing two-solution cap.

The resulting inputs and uniqueness results are documented in the Week 3
report and benchmark table.
