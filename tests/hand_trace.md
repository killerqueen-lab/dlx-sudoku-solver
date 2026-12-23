# Hand Trace: Knuth's 6 x 7 Exact-Cover Example

This hand trace follows the same 6-row, 7-column matrix used by
[`testCoreDLX`](Test.cpp) and the program's unit test. Columns are primary
constraints; each must be covered exactly once.

## Input matrix

| Row | A | B | C | D | E | F | G |
|---|---:|---:|---:|---:|---:|---:|---:|
| R1 |  |  | X |  | X | X |  |
| R2 | X |  |  | X |  |  | X |
| R3 |  | X | X |  |  | X |  |
| R4 | X |  |  | X |  |  |  |
| R5 |  | X |  |  |  |  | X |
| R6 |  |  |  | X | X |  | X |

The row-to-column mapping in the implementation is:

| Row ID | Covered columns |
|---|---|
| R1 | C, E, F |
| R2 | A, D, G |
| R3 | B, C, F |
| R4 | A, D |
| R5 | B, G |
| R6 | D, E, G |

Initial column sizes are `A=2, B=2, C=2, D=3, E=2, F=2, G=3`.
The minimum-size heuristic selects A first (ties are resolved by the
left-to-right header order).

## Search and rollback table

| Step | Action | Remaining primary-column sizes | Outcome |
|---:|---|---|---|
| 1 | Choose A; try R2. Cover A, then D and G from R2. | B=1, C=2, E=1, F=2 | R2 conflicts remove R5 and R6 from the remaining vertical lists. |
| 2 | Choose B (first minimum); select R3. Cover B, C, and F. | E=0 | No row can satisfy E, so this branch fails. |
| 3 | Return from the failed R2 branch. Uncover G, D, and A in reverse order. | A=2, B=2, C=2, D=3, E=2, F=2, G=3 | The original matrix state is restored before the next candidate. |
| 4 | Try R4 for A. Cover A and D. | B=2, C=2, E=1, F=2, G=1 | The D-column conflict removes R2 and R6; E has the smallest size. |
| 5 | Select R1 for E. Cover E, C, and F. | B=1, G=1 | R3 is removed because it also uses C and F. |
| 6 | Select R5 to cover B and G. | No primary columns remain | A solution is found. |

## Result comparison

The selected rows cover each column once:

| Selected row | Columns covered |
|---|---|
| R4 | A, D |
| R1 | C, E, F |
| R5 | B, G |
| **Union** | **A, B, C, D, E, F, G** |

The solution is therefore `{R1, R4, R5}`. The unit test calls `solve(0)`,
sorts the returned row IDs, and compares them with `{1, 4, 5}`. This matches
the hand-traced exact cover.

## What cover and uncover change

1. `cover(A)` removes A from the horizontal ring of active constraints.
2. For every row still linked in A, it unlinks that row's other nodes from
   their columns and decrements those column sizes.
3. Recursion selects a candidate row and covers its other columns; those
   columns can no longer be selected by another row in the same solution.
4. When a branch fails or returns, `uncover` visits affected rows and nodes
   in reverse order, increments sizes, and restores the saved neighbor links.
   Finally, the column header is reinserted into its horizontal ring.
5. Reversing the update order restores the precise prior state, including
   candidates removed by nested covers. The next candidate can safely reuse
   the same matrix.

