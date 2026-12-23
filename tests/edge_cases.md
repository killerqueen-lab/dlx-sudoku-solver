# Edge Cases and Test Evidence

The test suite is implemented in [`Test.cpp`](Test.cpp) and is executed by
`build\dlx_sudoku.exe` before the benchmarks.

| Case | Input / setup | Expected behavior | Verification |
|---|---|---|---|
| Empty Sudoku grid | 81 dots in `parse`; 81 zeroes in the multiple-solution benchmark | Syntactically valid; the solver finds at least two solutions when asked for at most two | `testSudoku` checks parsing; benchmark checks valid input and observes two solutions |
| Duplicate clues | First row begins `55`, all other cells blank | Reject input before building or searching the DLX matrix; return an explanatory error | `testSudoku` asserts `validInput == false` and a non-empty error |
| Invalid character | An 81-character puzzle begins with `x` | Reject input as malformed | `testSudoku` asserts `validInput == false` |
| Wrong input length | `"123"` | Reject input with a length error | `testSudoku` asserts `validInput == false` and a non-empty error |
| Exact-cover rollback | Knuth 6 x 7 matrix; the first branch using R2 fails | Restore the matrix and find `{R1, R4, R5}` in a later branch | See the step-by-step [hand trace](hand_trace.md) and the core unit test |
| N-Queens with no solution | N=3 | Return zero solutions and an empty sample placement | `testNQueens` asserts both results |
| N-Queens smallest positive board | N=1 | The only square is selected; one solution exists | `testNQueens` asserts one solution at column 0 |

The empty grid is a valid puzzle with many completions, not a malformed
zero-length input. The parser separately rejects a zero-length string
because it does not contain 81 cells.

