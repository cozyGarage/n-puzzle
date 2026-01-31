# Heuristic Functions for N-Puzzle

## What is a Heuristic?

A **heuristic function** h(n) estimates the cost from a given state n to the goal state. In the context of the N-puzzle, it estimates the minimum number of moves needed to solve the puzzle from the current configuration.

## Properties of Heuristics

### Admissibility

A heuristic is **admissible** if it never overestimates the actual cost to reach the goal:

```
∀n: h(n) ≤ h*(n)
```

where h*(n) is the true optimal cost from n to the goal.

**Why it matters**: A* with an admissible heuristic is guaranteed to find the optimal solution.

### Consistency (Monotonicity)

A heuristic is **consistent** if for every node n and its successor n':

```
h(n) ≤ cost(n, n') + h(n')
```

**Why it matters**: Consistency implies admissibility. A* with a consistent heuristic never needs to re-open closed nodes.

### Dominance

Heuristic h₂ **dominates** h₁ if:

```
∀n: h₂(n) ≥ h₁(n) and both are admissible
```

**Why it matters**: A* with a dominating heuristic expands fewer or equal nodes.

---

## Implemented Heuristics

### 1. Zero Heuristic (h₀)

```cpp
h(n) = 0
```

**Properties**:
- Admissible: Yes (0 ≤ any non-negative cost)
- Consistent: Yes
- Dominated by: Everything

**Use case**: Turns A* into Uniform-Cost Search. Useful as a baseline.

**Performance**: Very poor. Expands many unnecessary nodes.

---

### 2. Misplaced Tiles / Hamming Distance (h₁)

```cpp
h(n) = count of tiles not in their goal position (excluding empty tile)
```

**Example**:
```
Current:      Goal:         Misplaced: {2, 3, 8} = 3
1 2 3         1 2 3
8 . 4    vs   8 . 4
7 5 6         7 6 5
    ↑ ↑
```

**Properties**:
- Admissible: Yes (each misplaced tile needs at least 1 move)
- Consistent: Yes
- Dominated by: Manhattan Distance

**Implementation**:
```cpp
int misplacedTiles(const Puzzle& puzzle) {
    int count = 0;
    for (each tile t at position p) {
        if (t != 0 && p != goal_position[t]) {
            count++;
        }
    }
    return count;
}
```

**Performance**: Better than h₀, but weak for large puzzles.

---

### 3. Manhattan Distance (h₂) ⭐ MANDATORY

```cpp
h(n) = Σ |row(tile) - goal_row(tile)| + |col(tile) - goal_col(tile)|
```

Sum of the horizontal and vertical distances of each tile from its goal position.

**Example**:
```
Current:      Goal:
2 8 3         1 2 3
1 6 4    vs   8 . 4
7 . 5         7 6 5

Tile 1: |1-0| + |0-0| = 1
Tile 2: |0-0| + |0-1| = 1
Tile 6: |1-2| + |1-1| = 1
Tile 8: |0-1| + |1-0| = 2
Total Manhattan Distance = 5
```

**Properties**:
- Admissible: Yes (each tile must move at least this distance)
- Consistent: Yes
- Dominates: Misplaced Tiles

**Proof of Admissibility**:
Each tile can move at most 1 position per move. The Manhattan distance represents the minimum number of moves for each tile individually. Since tiles can't teleport, this is a lower bound.

**Implementation**:
```cpp
int manhattanDistance(const Puzzle& puzzle) {
    int distance = 0;
    for (int i = 0; i < size * size; ++i) {
        int tile = board[i];
        if (tile == 0) continue;
        
        int currentRow = i / size;
        int currentCol = i % size;
        int goalRow = goalPosition[tile].row;
        int goalCol = goalPosition[tile].col;
        
        distance += abs(currentRow - goalRow) + abs(currentCol - goalCol);
    }
    return distance;
}
```

**Performance**: Excellent balance of computation cost and effectiveness.

---

### 4. Linear Conflict (h₃) ⭐ RECOMMENDED

```cpp
h(n) = Manhattan Distance + 2 × (row conflicts + column conflicts)
```

**What is a Linear Conflict?**

A linear conflict occurs when:
1. Two tiles are in their goal row (or column)
2. The tiles are in reversed order relative to their goal positions
3. One tile must move out of the row to let the other pass

**Example**:
```
Current row: [3, 1, 2]    Goal row: [1, 2, 3]

Tile 3 and Tile 1 are both in goal row 0, but 3 is before 1.
They have a linear conflict: 3 must move down, then back up.
This adds at least 2 moves beyond Manhattan distance.
```

**Properties**:
- Admissible: Yes (each conflict requires 2 additional moves minimum)
- Consistent: Yes
- Dominates: Manhattan Distance

**Proof of Admissibility**:
When two tiles are in conflict, at least one must leave the row/column and return. That's a minimum of 2 additional moves not counted by Manhattan distance.

**Implementation**:
```cpp
int linearConflict(const Puzzle& puzzle) {
    int conflicts = 0;
    
    // Row conflicts
    for (int row = 0; row < size; ++row) {
        for (int i = 0; i < size; ++i) {
            int tile_i = board[row * size + i];
            if (tile_i == 0 || goalRow[tile_i] != row) continue;
            
            for (int j = i + 1; j < size; ++j) {
                int tile_j = board[row * size + j];
                if (tile_j == 0 || goalRow[tile_j] != row) continue;
                
                // Both tiles in goal row, check if reversed
                if (goalCol[tile_i] > goalCol[tile_j]) {
                    conflicts++;
                }
            }
        }
    }
    
    // Column conflicts (similar logic)
    // ...
    
    return manhattanDistance(puzzle) + 2 * conflicts;
}
```

**Performance**: Best practical heuristic. Significantly reduces nodes expanded.

---

## Heuristic Comparison

### Theoretical Relationship

```
h₀ ≤ h₁ ≤ h₂ ≤ h₃
Zero ≤ Misplaced ≤ Manhattan ≤ Linear Conflict
```

### Practical Performance (3×3 puzzle, random instances)

| Heuristic | Avg Nodes Expanded | Avg Time |
|-----------|-------------------|----------|
| Zero (h₀) | ~100,000 | ~100 ms |
| Misplaced (h₁) | ~500 | ~5 ms |
| Manhattan (h₂) | ~50 | ~1 ms |
| Linear Conflict (h₃) | ~30 | ~1 ms |

### Practical Performance (4×4 puzzle, random instances)

| Heuristic | Avg Nodes Expanded | Avg Time |
|-----------|-------------------|----------|
| Misplaced (h₁) | Infeasible | - |
| Manhattan (h₂) | ~100,000 | ~1 s |
| Linear Conflict (h₃) | ~10,000 | ~0.1 s |

---

## Advanced Heuristics (Not Implemented)

### Pattern Databases

Precompute optimal distances for subsets of tiles:
- Split puzzle into disjoint groups (e.g., corners, edges)
- Store optimal solutions for each group in lookup table
- Heuristic = sum of group distances

**Example 4-puzzle patterns**:
- 5-5-5: Three groups of 5 tiles
- 6-6-3: Asymmetric grouping
- 7-8: Two groups (one with 7, one with 8 tiles)

**Memory**: 100MB - 10GB depending on pattern
**Speedup**: 10× - 1000× over Linear Conflict

### Walking Distance

More sophisticated analysis of row/column movements:
- Considers interaction between rows and columns
- Requires precomputation
- Dominates Linear Conflict

### Inversion Distance

Based on the number of inversions needed to sort the puzzle.

---

## Choosing a Heuristic

| Puzzle Size | Recommended Heuristic |
|-------------|----------------------|
| 3×3 | Any (all fast) |
| 4×4 | Linear Conflict |
| 5×5 | Linear Conflict + IDA* |
| 6×6+ | Pattern Databases |

**Trade-offs**:
- Better heuristic = fewer nodes expanded
- Better heuristic = more computation per node
- Sweet spot is usually Linear Conflict for puzzles up to 5×5

---

## References

1. Nilsson, N. J. (1971). Problem-Solving Methods in Artificial Intelligence.
2. Pearl, J. (1984). Heuristics: Intelligent Search Strategies.
3. Korf, R. E. (1985). Depth-first iterative-deepening.
4. Hansson, O., et al. (1992). Linear Conflict Heuristic.
5. Culberson, J., & Schaeffer, J. (1998). Pattern Databases.
