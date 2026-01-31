# N-Puzzle Solvability Theory

## The Solvability Problem

Not every arrangement of tiles in an N-puzzle can be solved. Exactly **half** of all possible permutations are reachable from any given starting configuration.

## Understanding Inversions

An **inversion** is a pair of tiles (a, b) where:
- a appears before b in the puzzle (reading left-to-right, top-to-bottom)
- a > b (in terms of goal position ordering)

### Example (3-puzzle with row-major goal)

```
Puzzle:        Linear order: [1, 2, 3, 8, 0, 4, 7, 6, 5]
1 2 3          
8 . 4          Inversions (ignoring 0):
7 6 5          - 8 before 4, 7, 6, 5 → 4 inversions
               - 7 before 6, 5 → 2 inversions
               - 6 before 5 → 1 inversion
               
               Total: 7 inversions (odd)
```

## Solvability Rules

### For Odd-Sized Puzzles (3×3, 5×5, 7×7, ...)

A puzzle is solvable if and only if the number of inversions is **even**.

```
Solvable ⟺ inversions ≡ 0 (mod 2)
```

### For Even-Sized Puzzles (4×4, 6×6, 8×8, ...)

A puzzle is solvable if and only if:

```
(inversions + blank_row_from_bottom) ≡ 0 (mod 2)
```

Where `blank_row_from_bottom` is the row of the empty cell counting from the bottom (1-indexed).

**Alternative formulation**:
- If blank is on an even row from bottom → inversions must be odd
- If blank is on an odd row from bottom → inversions must be even

## For Snail/Spiral Goal Pattern

When using the snail pattern (as in this project), we need to count inversions relative to the goal positions in the snail order.

### Algorithm

```cpp
bool isSolvable(const Puzzle& puzzle) {
    // Map tiles to their goal positions
    vector<int> goalPos(size * size);
    for (int i = 0; i < size * size; ++i) {
        goalPos[goalBoard[i]] = i;
    }
    
    // Count inversions based on goal position ordering
    int inversions = 0;
    for (int i = 0; i < size * size; ++i) {
        if (board[i] == 0) continue;
        for (int j = i + 1; j < size * size; ++j) {
            if (board[j] == 0) continue;
            // Inversion if goalPos[board[i]] > goalPos[board[j]]
            if (goalPos[board[i]] > goalPos[board[j]]) {
                inversions++;
            }
        }
    }
    
    // For snail pattern, also consider distance of blank from goal
    int blankDistance = /* distance of blank from its goal position */;
    
    if (size % 2 == 1) {
        return inversions % 2 == 0;
    } else {
        return (inversions + blankDistance) % 2 == 0;
    }
}
```

## Mathematical Foundation

### Permutation Parity

The set of all tile arrangements forms the symmetric group S_n where n = N² - 1.

- Every slide move is a **transposition** (swapping blank with a tile)
- Transpositions are **odd permutations**
- The goal state is the **identity permutation** (even)

From the starting position to the goal:
- Number of horizontal moves of blank ≡ 0 (mod 2) (blank returns to same column)
- Number of vertical moves of blank ≡ 0 (mod 2) (blank returns to same row)

Therefore, total moves is **even**, meaning we can only reach even permutations from the goal.

### The Alternating Group

The set of solvable positions forms the **alternating group** A_n, which contains exactly half of all permutations (those with even parity).

For the 3-puzzle:
- Total arrangements: 9! = 362,880
- Solvable arrangements: 9!/2 = 181,440

## Proof Sketch

1. Any valid move is a transposition (odd permutation)
2. Even number of transpositions = even permutation = identity parity
3. Goal is identity → reachable states are those with same parity
4. Moving blank horizontally/vertically changes row/col of blank
5. For blank to return to goal position: even total moves
6. This connects inversions and blank position

## Unsolvable Puzzle Examples

### 3×3 Unsolvable (for snail goal)
```
1 2 3       Goal:  1 2 3
4 5 6              8 . 4
8 7 .              7 6 5

This is unsolvable because...
Inversions calculated relative to snail goal = odd
```

### 4×4 Unsolvable
```
1  2  3  4      Blank at row 4 (from bottom: row 1)
5  6  7  8      Need inversions to be ODD
9 10 11 12      But inversions = 0 (even)
13 15 14  .     → Unsolvable!
```

## Why Check Solvability?

1. **Save computation time**: Don't spend hours on impossible puzzles
2. **User feedback**: Tell users immediately if puzzle can't be solved
3. **Random generation**: Ensure generated puzzles are solvable

## Complexity

The solvability check runs in O(N⁴) time in the naive implementation (counting all pairs). This can be optimized to O(N² log N) using merge sort to count inversions.

## References

1. Johnson, W. W., & Story, W. E. (1879). Notes on the "15" puzzle.
2. Archer, A. F. (1999). A Modern Treatment of the 15 Puzzle.
3. Wilson, R. M. (1974). Graph Puzzles, Homotopy, and the Alternating Group.
