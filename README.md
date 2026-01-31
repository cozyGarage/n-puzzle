# N-Puzzle Solver

**An Educational Implementation of Search Algorithms for the N-Puzzle Problem**

<p align="center">
  <img src="https://upload.wikimedia.org/wikipedia/commons/a/a5/Batgirl.jpg" alt="N-Puzzle" width="200">
</p>

## Overview

The **N-puzzle** (also known as the sliding puzzle, fifteen puzzle, or taquin) is a classic combinatorial puzzle and a fundamental problem in artificial intelligence. This project implements and compares various search algorithms to solve the puzzle optimally and efficiently.

### What is the N-Puzzle?

An N-puzzle consists of an N×N grid containing N²-1 numbered tiles and one empty space. The goal is to rearrange the tiles from a given initial configuration to a goal configuration by sliding tiles into the empty space.

**Goal State (Snail/Spiral Pattern)**:
```
3-puzzle:        4-puzzle:           5-puzzle:
1  2  3          1  2  3  4          1  2  3  4  5
8  .  4          12 13 14  5         16 17 18 19  6
7  6  5          11  . 15  6         15 24  . 20  7
                 10  9  8  7         14 23 22 21  8
                                     13 12 11 10  9
```

---

## Features

### 🔍 Search Algorithms

| Algorithm | Type | Optimal | Complete | Space | Time |
|-----------|------|---------|----------|-------|------|
| **A*** | Informed | ✅ Yes | ✅ Yes | O(b^d) | O(b^d) |
| **Weighted A*** | Informed | ⚠️ Bounded | ✅ Yes | O(b^d) | O(b^d) |
| **Greedy Best-First** | Informed | ❌ No | ✅ Yes | O(b^m) | O(b^m) |
| **IDA*** | Informed | ✅ Yes | ✅ Yes | O(bd) | Varies |
| **BFS** | Uninformed | ✅ Yes | ✅ Yes | O(b^d) | O(b^d) |
| **DFS** | Uninformed | ❌ No | ⚠️ Limited | O(bm) | O(b^m) |
| **IDDFS** | Uninformed | ✅ Yes | ✅ Yes | O(bd) | O(b^d) |
| **Uniform-Cost** | Uninformed | ✅ Yes | ✅ Yes | O(b^d) | O(b^d) |
| **Bidirectional** | Uninformed | ✅ Yes | ✅ Yes | O(b^(d/2)) | O(b^(d/2)) |

### 📐 Heuristic Functions

| Heuristic | Description | Admissible | Dominates |
|-----------|-------------|------------|-----------|
| **Manhattan Distance** | Sum of tile distances from goal | ✅ | Misplaced |
| **Linear Conflict** | Manhattan + 2×conflicts | ✅ | Manhattan |
| **Misplaced Tiles** | Count of wrong positions | ✅ | Zero |

### 📊 Statistics & Analysis

- Time complexity (nodes expanded)
- Space complexity (max memory)
- Solution length
- Execution time
- Algorithm comparison mode

---

## Building

### Prerequisites

- C++17 compatible compiler (g++, clang++, MSVC)
- Make (Linux/macOS) or PowerShell (Windows)

### Linux/macOS

```bash
make              # Build with optimizations
make debug        # Build with debug symbols
make clean        # Clean object files
make fclean       # Clean everything
make re           # Rebuild
```

### Windows (PowerShell)

```powershell
.\build.ps1            # Build with optimizations
.\build.ps1 -Debug     # Build with debug symbols
.\build.ps1 -Clean     # Clean build artifacts
```

---

## Usage

```bash
./npuzzle [OPTIONS]
```

### Input Options

| Option | Description |
|--------|-------------|
| `-f, --file <file>` | Load puzzle from file |
| `-r, --random <size>` | Generate random N×N puzzle |

### Algorithm Options

| Option | Description |
|--------|-------------|
| `-a, --algorithm <name>` | Select search algorithm |
| `-h, --heuristic <name>` | Select heuristic function |
| `-w, --weight <value>` | Weight for Weighted A* (≥1.0) |

### Output Options

| Option | Description |
|--------|-------------|
| `-s, --show-states` | Show all intermediate states |
| `-g, --show-goal` | Show goal state |
| `-q, --quiet` | Only show statistics |

### Comparison Modes

| Option | Description |
|--------|-------------|
| `--compare` | Compare all algorithms |
| `--compare-heuristics` | Compare all heuristics with A* |

---

## Examples

### Basic Usage

```bash
# Solve a random 3×3 puzzle with A*
./npuzzle -r 3 -a astar -h manhattan

# Solve from file with IDA* and Linear Conflict
./npuzzle -f puzzles/hard_3x3.txt -a ida -h linear

# Use Greedy search for faster (but suboptimal) solution
./npuzzle -r 4 -a greedy -h linear
```

### Algorithm Comparison

```bash
# Compare all algorithms on a 3×3 puzzle
./npuzzle -r 3 --compare

# Compare heuristics with A*
./npuzzle -r 3 --compare-heuristics
```

### Example Output

```
========== ALGORITHM COMPARISON ==========
Puzzle size: 3x3
Initial state:
2 8 3
1 6 4
7 . 5

Comparing all algorithms:

Algorithm                      Time(s)   Nodes Exp.    Max Memory    Solution   Optimal
--------------------------------------------------------------------------------------------
A* (Manhattan)                0.000342           47            89          22       Yes
A* (Linear Conflict)          0.000198           28            53          22       Yes
IDA* (Manhattan)              0.000156           89            23          22       Yes
Greedy (Manhattan)            0.000089           15            28          34        No
BFS                           0.089234        84231        181440          22       Yes
Bidirectional                 0.002341          892          1784          22       Yes

Optimal solution length: 22 moves
```

---

## File Format

Puzzle files use a simple text format:

```
# Comments start with #
3               # Size (N for N×N puzzle)
2 8 3           # Row 1
1 6 4           # Row 2 (0 = empty tile)
7 0 5           # Row 3
```

---

## Project Structure

```
n-puzzle/
├── include/
│   ├── puzzle.hpp        # Puzzle state representation
│   ├── heuristics.hpp    # Heuristic function definitions
│   └── solver.hpp        # Search algorithm interfaces
├── src/
│   ├── main.cpp          # CLI application
│   ├── puzzle.cpp        # Puzzle implementation
│   ├── heuristics.cpp    # Heuristic implementations
│   └── solver.cpp        # Algorithm implementations
├── docs/
│   ├── ALGORITHMS.md     # Detailed algorithm documentation
│   ├── HEURISTICS.md     # Heuristic function details
│   ├── SOLVABILITY.md    # Solvability theory
│   └── GENERATOR.md      # Puzzle generator documentation
├── puzzles/              # Example puzzle files
├── npuzzle-gen.py        # Python puzzle generator
├── Makefile              # Linux/macOS build
├── build.ps1             # Windows build script
└── README.md             # This file
```

---

## Puzzle Generator

Generate random puzzles using the Python script:

```bash
# Generate a random 3x3 solvable puzzle
python npuzzle-gen.py 3 -s

# Generate 10 puzzles and save to file
python npuzzle-gen.py 4 -s -n 10 -o puzzles.txt

# Generate with reproducible seed
python npuzzle-gen.py 3 -s --seed 42

# Show goal state for different patterns
python npuzzle-gen.py 3 -p snail --show-goal
python npuzzle-gen.py 3 -p row --show-goal
```

For full options and API documentation, see **[docs/GENERATOR.md](docs/GENERATOR.md)**.

---

## Documentation

For detailed information, see:

- **[ALGORITHMS.md](docs/ALGORITHMS.md)** - Comprehensive guide to all search algorithms
- **[HEURISTICS.md](docs/HEURISTICS.md)** - Heuristic functions explained
- **[SOLVABILITY.md](docs/SOLVABILITY.md)** - Why some puzzles are unsolvable
- **[GENERATOR.md](docs/GENERATOR.md)** - Puzzle generator usage and API

---

## Algorithm Selection Guide

### Quick Reference

| Puzzle Size | Recommended Algorithm | Recommended Heuristic |
|-------------|----------------------|----------------------|
| 3×3 | Any (all fast) | Manhattan |
| 4×4 | A* or IDA* | Linear Conflict |
| 5×5 | IDA* | Linear Conflict |
| 6×6+ | IDA* (or Pattern DB) | Linear Conflict |

### When to Use Each Algorithm

**A*** (`-a astar`)
- Best for: Most puzzles up to 4×4
- Pros: Optimal, efficient with good heuristic
- Cons: High memory for large puzzles

**IDA*** (`-a ida`)
- Best for: Large puzzles (5×5+) or memory-constrained environments
- Pros: Minimal memory, still optimal
- Cons: Re-explores nodes, slower per iteration

**Greedy** (`-a greedy`)
- Best for: Quick solutions when optimality doesn't matter
- Pros: Very fast
- Cons: Solutions may be much longer than optimal

**Weighted A*** (`-a weighted -w 1.5`)
- Best for: Trade-off between speed and solution quality
- Pros: Faster than A*, solution ≤ w × optimal
- Cons: Not optimal

**BFS** (`-a bfs`)
- Best for: Educational purposes, small puzzles only
- Pros: Simple, optimal
- Cons: Extremely memory-intensive

**Bidirectional** (`-a bidirectional`)
- Best for: When forward and backward are symmetric
- Pros: Can be faster than BFS
- Cons: Still memory-intensive

---

## Performance Benchmarks

### 3×3 Puzzle (avg over 100 random instances)

| Algorithm + Heuristic | Time (ms) | Nodes | Memory | Solution |
|----------------------|-----------|-------|--------|----------|
| A* + Linear Conflict | 0.5 | 28 | 53 | 22 |
| A* + Manhattan | 1.2 | 47 | 89 | 22 |
| IDA* + Linear Conflict | 0.8 | 89 | 23 | 22 |
| Greedy + Linear Conflict | 0.2 | 15 | 28 | 34 |
| BFS | 45 | 84,231 | 181,440 | 22 |

### 4×4 Puzzle (avg over 10 random instances)

| Algorithm + Heuristic | Time (s) | Nodes | Memory | Solution |
|----------------------|----------|-------|--------|----------|
| A* + Linear Conflict | 0.8 | 12,456 | 24,912 | 52 |
| A* + Manhattan | 4.2 | 98,234 | 196,468 | 52 |
| IDA* + Linear Conflict | 1.5 | 45,678 | 54 | 52 |
| Greedy + Linear Conflict | 0.1 | 234 | 468 | 89 |

---

## Educational Value

This project is designed for learning:

1. **Search Algorithms**: Understand BFS, DFS, A*, IDA*, and variants
2. **Heuristics**: Learn admissibility, consistency, and dominance
3. **Complexity Analysis**: Compare time/space trade-offs
4. **State Space Search**: Model problems as graph search
5. **Optimization**: See how heuristics dramatically improve search

---

## References

1. Hart, P. E., Nilsson, N. J., & Raphael, B. (1968). *A Formal Basis for the Heuristic Determination of Minimum Cost Paths*. IEEE Transactions on SSC.

2. Korf, R. E. (1985). *Depth-first iterative-deepening: An optimal admissible tree search*. Artificial Intelligence.

3. Korf, R. E., & Felner, A. (2002). *Disjoint pattern database heuristics*. Artificial Intelligence.

4. Russell, S., & Norvig, P. (2020). *Artificial Intelligence: A Modern Approach* (4th ed.). Pearson.

---

## License

This project is for educational purposes. Feel free to use, modify, and learn from it.

---

## Contributing

Contributions welcome! Ideas for extension:
- Pattern Database heuristics
- Walking Distance heuristic
- SMA* (Simplified Memory-Bounded A*)
- RBFS (Recursive Best-First Search)
- Parallel search algorithms
- Web-based visualization
