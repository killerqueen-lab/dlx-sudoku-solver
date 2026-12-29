# Sudoku and N-Queens Benchmarks

The complete measurements below are based on output supplied on 2026-12-30.
Times vary by machine and build configuration; the input, solution cap,
guesses, and backtracks identify what was measured. Sudoku uses
`maxSolutions=2`, which is sufficient to distinguish a unique puzzle from one
with multiple solutions.

## Sudoku inputs and results

| Puzzle | Puzzle rows (0 means blank) | Solutions found | Time (us) | Guesses | Backtracks |
|---|---|---:|---:|---:|---:|
| Easy | `530070000` / `600195000` / `098000060` / `800060003` / `400803001` / `700020006` / `060000280` / `000419005` / `000080079` | 1 (unique) | 377 | 81 | 81 |
| Medium | `000260701` / `680070090` / `190004500` / `820100040` / `004602900` / `050003028` / `009300074` / `040050036` / `703018000` | 1 (unique) | 325 | 81 | 81 |
| Hard | `000000000` / `000003085` / `001020000` / `000507000` / `004000100` / `090000000` / `500000073` / `002010000` / `000040009` | 1 (unique) | 409 | 81 | 81 |
| Expert | `000000010` / `400000000` / `020000000` / `000050407` / `008000300` / `001090000` / `300400200` / `050100000` / `000806000` | 1 (unique) | 579 | 81 | 81 |
| AI Escargot | `100007090` / `030020008` / `009600500` / `005300900` / `010080002` / `600004000` / `300000010` / `040000007` / `007000300` | 1 (unique) | 647 | 1,735 | 1,806 |
| Multiple solutions | 81 zeroes (empty 9 x 9 grid) | 2 found; search stopped at cap | 587 | 85 | 4 |
| Conflicting clues | `550000000` / `000000000` / `000000000` / `000000000` / `000000000` / `000000000` / `000000000` / `000000000` / `000000000` | Rejected before search | — | — | — |

The first five puzzles have one solution within the two-solution search cap.
The all-empty grid demonstrates the cap: the solver finds two distinct
solutions and stops, rather than enumerating all Sudoku grids.
The conflicting-clues input repeats `5` in the first row. The benchmark
output confirms input validation rejects it before constructing the
exact-cover matrix, so no search statistics are produced.

## N-Queens counts

The same DLX engine solves N-Queens with `2N` primary row/column constraints
and `4N-2` secondary diagonal constraints.

| N | Solutions | Time (us) |
|---:|---:|---:|
| 4 | 2 | 36 |
| 8 | 92 | 265 |
| 10 | 724 | 2,879 |
| 12 | 14,200 | 64,363 |
| 14 | 365,596 | 1,481,773 |

One N=8 placement, shown as the one-based column for each row, is
`1, 5, 8, 6, 3, 7, 2, 4`.

## Reproduction

Build using the VS Code task described in the repository
[README](../README.md), then run `build\dlx_sudoku.exe`. The executable
runs the unit tests before printing these benchmark categories. The
benchmark inputs are defined in [`Test.cpp`](Test.cpp).

