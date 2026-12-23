# Week 1 Report: Sudoku with Dancing Links

## 1. General introduction

This project applies Donald Knuth's Dancing Links (DLX) implementation of
Algorithm X to the exact-cover problem and uses it to solve 9 x 9 Sudoku.
The central idea is to express every legal choice as a sparse row of
constraints, then recursively select rows until every required constraint
has been satisfied exactly once.

The project also reuses the same engine for N-Queens. That bonus demonstrates
how primary and secondary exact-cover columns express both mandatory
constraints and constraints that may be used at most once.

## 2. Problem restatement

Given a Sudoku board with digits 1 through 9 and blank cells, find a complete
board that:

1. assigns one digit to every cell;
2. uses every digit exactly once in every row;
3. uses every digit exactly once in every column; and
4. uses every digit exactly once in every 3 x 3 box.

The implementation accepts an 81-character string (`.` or `0` for a blank),
rejects malformed or duplicate clues, and can search for one solution or
stop after a requested maximum. A cap of two solutions is used to test
uniqueness.

## 3. Knowledge and techniques applied

- **Exact cover:** Given a binary matrix, select rows so every primary column
  is covered exactly once.
- **Sparse representation:** Store only nonzero matrix entries as nodes,
  linked horizontally within rows and vertically within columns.
- **Circular doubly linked lists:** Every node retains left, right, up, and
  down neighbors. Column headers additionally track their current node count.
- **Dancing Links:** Temporarily remove conflicting nodes by changing local
  neighbor pointers, then restore them by reversing the changes.
- **Algorithm X:** Choose an uncovered primary constraint, branch over the
  rows satisfying it, and recurse.
- **Minimum-remaining-values heuristic:** Select the smallest active column
  first, reducing branching and detecting impossible branches early.
- **Backtracking:** Return to the previous matrix state when a branch cannot
  complete all primary constraints.
- **Secondary constraints:** In N-Queens, each diagonal is allowed to be
  occupied zero or one times, so diagonals are secondary rather than
  mandatory columns.
- **Measurement and validation:** Record elapsed microseconds, guesses,
  backtracks, solution counts, and validate decoded Sudoku solutions.

## 4. Design and implementation

### 4.1 DLX core

[`Node.hpp`](../src/dlx/Node.hpp) defines `Node` and `ColumnNode`.
[`DLXMatrix.hpp`](../src/dlx/DLXMatrix.hpp) and
[`DLXMatrix.cpp`](../src/dlx/DLXMatrix.cpp) implement row insertion, primary
and secondary column headers, `cover`, `uncover`, column selection, and
recursive search.

`numPrimaryCols` determines which headers are linked into the root's
horizontal ring. Algorithm X selects from that ring only. Covering a
secondary column still removes its conflicting row nodes vertically, so
another selected queen cannot share that diagonal, but the secondary column
does not have to be covered.

### 4.2 Sudoku to exact cover

For a candidate assignment `(r, c, d)`—put digit `d` in row `r`, column `c`—
the canonical exact-cover matrix has 729 candidate rows and 324 constraints:

| Constraint family | Column indices | Meaning |
|---|---:|---|
| Cell | 0–80 | Every cell receives one digit |
| Row-digit | 81–161 | Every digit appears once per row |
| Column-digit | 162–242 | Every digit appears once per column |
| Box-digit | 243–323 | Every digit appears once per 3 x 3 box |

For zero-based indices, the four columns for a candidate are:

```text
cell       = 9*r + c
row-digit  = 81 + 9*r + (d - 1)
col-digit  = 162 + 9*c + (d - 1)
box-digit  = 243 + 9*(3*(r/3) + c/3) + (d - 1)
```

The row ID encodes `(r, c, d)` and is decoded after search. The puzzle
converter omits candidates inconsistent with the given clues; therefore the
canonical candidate space is 729 rows, while a particular puzzle's
materialized sparse matrix may contain fewer rows. Input validation checks
length, allowed characters, and duplicate givens in a row, column, or box.
Each returned solution is checked again and must preserve all givens.

These operations are implemented in
[`SudokuSolver.cpp`](../src/sudoku/SudokuSolver.cpp), with the public result
and board types in [`SudokuSolver.hpp`](../src/sudoku/SudokuSolver.hpp).

### 4.3 N-Queens bonus

Each possible queen placement `(r,c)` creates one exact-cover row:

- primary column `r`: place one queen in each board row;
- primary column `N+c`: place one queen in each board column;
- secondary diagonal column for `r-c`;
- secondary diagonal column for `r+c`.

There are `2N` primary columns and `2(2N-1) = 4N-2` secondary columns.
The solver invokes the same `DLXMatrix` with an unlimited solution cap and
returns the total and a sample placement. See
[`NQueensSolver.cpp`](../src/nqueens/NQueensSolver.cpp).

## 5. Cover, uncover, and search: step by step

Suppose Algorithm X chooses column `C`:

1. **Cover the header:** splice `C` out of the active horizontal header
   ring. It is no longer an unsatisfied constraint that needs to be chosen.
2. **Remove conflicting candidates:** for each row `i` in `C`, visit its
   other nodes `j`. Splice each `j` out of its vertical column list and
   decrement that column's size. Such a row can no longer be selected
   alongside a candidate in `C`.
3. **Branch:** select one remaining row `r` in `C`, add its row ID to the
   partial solution, and cover every other column used by `r`.
4. **Recurse:** if no primary headers remain, the partial solution is
   complete. If a primary column has size zero, the branch is impossible.
5. **Undo the branch:** remove `r` from the partial solution and uncover the
   other columns in reverse row order.
6. **Restore the chosen header:** after all candidates have been examined,
   uncover `C` itself.

The node's neighbor pointers are retained while it is unlinked. Thus
`uncover` can reconnect the exact original neighbors rather than searching
for where the node belonged. Reverse-order restoration is important because
later covers can temporarily remove nodes affected by earlier covers.

The concrete failed-R2 branch and successful `{R1, R4, R5}` branch are shown
in the [Knuth matrix hand trace](../tests/hand_trace.md). The Sudoku
large-scale case and edge-case traces are summarized in
[`benchmarks.md`](../tests/benchmarks.md) and
[`edge_cases.md`](../tests/edge_cases.md).

## 6. Complexity analysis

Let `k` be the number of nonzero entries in the sparse exact-cover matrix,
and let `q` be the number of candidate nodes removed by one cover operation.
Search time is data-dependent and can be exponential in the worst case:
Algorithm X may explore many candidate combinations. DLX does not remove
that worst-case search complexity; the smallest-column heuristic and sparse
updates reduce practical work.

An individual unlink or relink changes a constant number of pointers, so
that **primitive update is O(1)**. A cover/uncover operation over `q` affected
nodes takes O(q) total time because those nodes must be visited. The key
backtracking benefit is that restoring each node is O(1), with no scan or
copy of the whole matrix. A naive implementation that copies or reconstructs
an `O(k)` matrix at each recursive branch would spend O(k) on each undo;
DLX instead pays only for the nodes actually affected by that branch.
Consequently, memory usage is O(k), plus the recursion path and stored
solutions.

This distinction is important: saying that an entire `uncover` traversal is
O(1) would be inaccurate. DLX makes each individual undo operation O(1) and
the total undo proportional to the affected sparse entries, not the entire
matrix.

## 7. Completed requirements and self-explanation

| Requirement | Status and implementation |
|---|---|
| Sudoku exact-cover model | Implemented using 729 canonical `(cell,digit)` candidates and the 324 cell/row-digit/column-digit/box-digit constraints. Clue-incompatible candidates are omitted for each puzzle. |
| DLX linked structure and cover/uncover | Implemented in the core with circular row/column links, size counts, reversible pointer updates, and primary/secondary headers. |
| Algorithm X solution search | Implemented recursively using the smallest active primary column; supports a maximum solution count. |
| At least five puzzles and performance statistics | Six Sudoku inputs are benchmarked. Each prints solutions found, elapsed microseconds, guesses, and backtracks. See the recorded values in [benchmarks.md](../tests/benchmarks.md). |
| Step-by-step covering explanation | Explained above and demonstrated with state tables in [hand_trace.md](../tests/hand_trace.md). |
| Complexity discussion | Included above, distinguishing O(1) pointer changes from O(q) traversal of affected nodes and exponential worst-case search. |
| Hand-traceable example | Knuth's 6 x 7 matrix is hand-traced and compared to the unit test's `{R1, R4, R5}` result. |
| Large-scale input | AI Escargot is solved with measured time and search counters. |
| Edge cases | All-empty multi-solution grid, duplicate clues, invalid character, wrong-length handling, and N=3 unsatisfiable N-Queens are documented in [edge_cases.md](../tests/edge_cases.md). |
| N-Queens bonus | Implemented with the same DLX core and secondary diagonal constraints; counts are benchmarked for N=4, 8, 10, and 12. |
| Source and build/run instructions | Source is split under `src/`; the VS Code MSVC task builds into `build\`. See the root [README](../README.md). |

The written AI usage log is intentionally not included in this report or
repository changes, as it is to be completed separately.

## 8. Test evidence

The test harness in [`Test.cpp`](../tests/Test.cpp) checks:

- Knuth's exact-cover example has exactly one solution and that solution is
  `{R1, R4, R5}`;
- a known Sudoku puzzle is accepted, solved, and unique when searching up to
  two solutions;
- decoded Sudoku output satisfies all Sudoku constraints;
- duplicate clues, invalid characters, and wrong-length input are rejected;
- N=4 has two N-Queens solutions and N=3 has none; and
- benchmark N-Queens counts match 2, 92, 724, and 14,200 for N=4, 8, 10,
  and 12 respectively.

The final MSVC C++17 build was compiled with `/W4`; the executable reported
`All unit tests passed.` The run also produced six Sudoku benchmark entries
and the expected N-Queens counts. Runtime samples are recorded in
[benchmarks.md](../tests/benchmarks.md); they are machine-dependent.

## 9. Oral/live-defense preparation

- **Why exact cover?** A candidate Sudoku assignment simultaneously satisfies
  one cell constraint and three digit-placement constraints.
- **Why DLX rather than a dense matrix?** Sudoku candidate rows contain only
  four `1` values among 324 constraints. Linked sparse nodes make updates
  proportional to conflicts instead of scanning every zero.
- **Why restore in reverse order?** Nested covers can unlink a node more than
  once through different constraints. Reversing the operations restores
  each node's saved neighbors in a valid state.
- **Does DLX make the entire search polynomial?** No. Algorithm X remains
  exponential in the worst case; DLX makes sparse updates and backtracking
  efficient and the minimum-column heuristic reduces branching.
- **Why are N-Queens diagonals secondary?** Every row and column must contain
  a queen, but a diagonal is only forbidden from containing two queens; it
  is not required to contain any queen.
- **What does a uniqueness result mean?** With `maxSolutions=2`, one found
  solution means the search exhausted all alternatives and proved
  uniqueness; two found solutions prove non-uniqueness and stop the search.

## 10. Reference

Knuth, Donald E. *The Art of Computer Programming*, Volume 4B,
Section 7.2.2.1, “Dancing Links.”

