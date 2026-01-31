# N-Puzzle Generator Documentation

## Overview

`npuzzle-gen.py` is a robust Python script for generating random N-puzzle configurations. It supports multiple goal patterns, output formats, and batch generation with reproducibility.

---

## Quick Start

```bash
# Generate a random 3x3 puzzle
python npuzzle-gen.py 3

# Generate a solvable 4x4 puzzle
python npuzzle-gen.py 4 -s

# Generate an unsolvable puzzle
python npuzzle-gen.py 3 -u

# Save to file
python npuzzle-gen.py 4 -s -o puzzle.txt
```

---

## Command Line Interface

### Synopsis

```
npuzzle-gen.py [-h] [-s | -u] [-i ITERATIONS] [--seed SEED]
               [-p {snail,row,column}] [-f {standard,compact,json}]
               [-o OUTPUT] [-n COUNT] [--show-goal] [-q]
               size
```

### Arguments

| Argument | Description |
|----------|-------------|
| `size` | Puzzle dimension (N for NxN grid). Must be ≥ 2. |

### Options

| Option | Long Form | Description |
|--------|-----------|-------------|
| `-s` | `--solvable` | Generate a solvable puzzle |
| `-u` | `--unsolvable` | Generate an unsolvable puzzle |
| `-i N` | `--iterations N` | Number of shuffle moves (default: 10000) |
| | `--seed N` | Random seed for reproducibility |
| `-p TYPE` | `--pattern TYPE` | Goal pattern: snail, row, column (default: snail) |
| `-f FMT` | `--format FMT` | Output format: standard, compact, json |
| `-o FILE` | `--output FILE` | Output file (default: stdout) |
| `-n N` | `--count N` | Number of puzzles to generate |
| | `--show-goal` | Show goal state and exit |
| `-q` | `--quiet` | Suppress comments in output |
| `-h` | `--help` | Show help message |

---

## Goal Patterns

The generator supports three goal state patterns:

### Snail Pattern (Default)

The spiral/snail pattern wraps around clockwise:

```
3x3 Snail:     4x4 Snail:        5x5 Snail:
1 2 3          1  2  3  4        1  2  3  4  5
8 . 4          12 13 14  5       16 17 18 19  6
7 6 5          11  . 15  6       15 24  . 20  7
               10  9  8  7       14 23 22 21  8
                                 13 12 11 10  9
```

### Row-Major Pattern

Standard left-to-right, top-to-bottom ordering:

```
3x3 Row:       4x4 Row:
1 2 3          1  2  3  4
4 5 6          5  6  7  8
7 8 .          9 10 11 12
               13 14 15  .
```

### Column-Major Pattern

Top-to-bottom, left-to-right ordering:

```
3x3 Column:    4x4 Column:
1 4 7          1  5  9 13
2 5 8          2  6 10 14
3 6 .          3  7 11 15
               4  8 12  .
```

---

## Output Formats

### Standard Format (default)

Human-readable with comments:

```
# This puzzle is solvable
# Size: 3x3

3
2 8 3
1 6 4
7 . 5
```

### Compact Format

Minimal format for piping:

```
3
2 8 3
1 6 4
7 0 5
```

### JSON Format

Structured format for programmatic use:

```json
{
  "size": 3,
  "solvable": true,
  "puzzle": [2, 8, 3, 1, 6, 4, 7, 0, 5],
  "goal": [1, 2, 3, 8, 0, 4, 7, 6, 5],
  "puzzle_2d": [[2, 8, 3], [1, 6, 4], [7, 0, 5]],
  "goal_2d": [[1, 2, 3], [8, 0, 4], [7, 6, 5]]
}
```

---

## Examples

### Basic Generation

```bash
# Random 3x3 (may be solvable or unsolvable)
python npuzzle-gen.py 3

# Always solvable
python npuzzle-gen.py 3 -s

# Always unsolvable
python npuzzle-gen.py 3 -u
```

### Controlling Difficulty

The `--iterations` flag controls how scrambled the puzzle becomes:

```bash
# Lightly scrambled (easier to solve)
python npuzzle-gen.py 3 -s -i 100

# Heavily scrambled (harder to solve)
python npuzzle-gen.py 3 -s -i 100000

# Default is 10000 iterations
python npuzzle-gen.py 3 -s
```

**Note**: More iterations don't always mean harder puzzles—after a certain point, the puzzle is randomly distributed regardless of additional shuffling.

### Reproducible Puzzles

Use `--seed` to generate the same puzzle every time:

```bash
# These will always produce the same puzzle
python npuzzle-gen.py 3 -s --seed 42
python npuzzle-gen.py 3 -s --seed 42  # Same output!

# Different seed, different puzzle
python npuzzle-gen.py 3 -s --seed 123
```

### Batch Generation

Generate multiple puzzles at once:

```bash
# Generate 10 solvable puzzles
python npuzzle-gen.py 3 -s -n 10

# Generate 100 puzzles and save to file
python npuzzle-gen.py 4 -s -n 100 -o puzzles.txt

# Generate as JSON array
python npuzzle-gen.py 3 -s -n 5 -f json -o puzzles.json
```

### Different Goal Patterns

```bash
# Snail pattern (default)
python npuzzle-gen.py 3 -p snail --show-goal

# Row-major pattern
python npuzzle-gen.py 3 -p row --show-goal

# Column-major pattern
python npuzzle-gen.py 3 -p column --show-goal
```

### Piping to Solver

```bash
# Generate and solve in one command
python npuzzle-gen.py 3 -s -f compact | ./npuzzle -f -

# Generate, save, and solve
python npuzzle-gen.py 4 -s -o puzzle.txt
./npuzzle -f puzzle.txt
```

---

## How It Works

### Puzzle Generation Algorithm

1. **Generate Goal State**: Create the target configuration based on the selected pattern
2. **Shuffle by Valid Moves**: Make N random valid moves (swapping empty with neighbor)
3. **Ensure Solvability**: 
   - Shuffled puzzle is always solvable (only valid moves were made)
   - If unsolvable requested, swap two tiles to break parity
4. **Verify**: Double-check solvability matches expectation

### Why Shuffle Instead of Random Permutation?

A random permutation would only have a 50% chance of being solvable. By starting from the goal and making legal moves, we guarantee solvability. To create unsolvable puzzles, we then intentionally break this property.

### Solvability Verification

The script verifies solvability using inversion counting:

```python
def is_solvable(puzzle, size, goal):
    inversions = count_inversions(puzzle, goal)
    blank_distance = |puzzle_blank_row - goal_blank_row|
    
    if size is odd:
        return inversions % 2 == 0
    else:
        return (inversions + blank_distance) % 2 == 0
```

---

## API Usage

The generator can be imported and used as a Python module:

```python
from npuzzle_gen import generate_puzzle, make_goal, GoalPattern

# Generate a puzzle
puzzle, is_solvable, goal = generate_puzzle(
    size=3,
    solvable=True,
    iterations=10000,
    pattern=GoalPattern.SNAIL,
    seed=42
)

# Get just the goal state
goal = make_goal(4, GoalPattern.SNAIL)

# Check solvability
from npuzzle_gen import is_solvable
solvable = is_solvable(puzzle, size=3, goal=goal)
```

### Function Reference

#### `generate_puzzle(size, solvable=None, iterations=10000, pattern=GoalPattern.SNAIL, seed=None)`

Generate a random puzzle configuration.

**Parameters:**
- `size` (int): Puzzle dimension (N for NxN)
- `solvable` (bool|None): True for solvable, False for unsolvable, None for random
- `iterations` (int): Number of shuffle moves
- `pattern` (GoalPattern): Goal pattern to use
- `seed` (int|None): Random seed for reproducibility

**Returns:** Tuple of (puzzle_list, is_solvable, goal_list)

#### `make_goal(size, pattern=GoalPattern.SNAIL)`

Generate the goal state for a puzzle.

**Parameters:**
- `size` (int): Puzzle dimension
- `pattern` (GoalPattern): Goal pattern

**Returns:** List of tile values in row-major order

#### `is_solvable(puzzle, size, goal)`

Check if a puzzle configuration is solvable.

**Parameters:**
- `puzzle` (List[int]): Current puzzle state
- `size` (int): Puzzle dimension
- `goal` (List[int]): Goal state

**Returns:** Boolean indicating solvability

---

## Error Handling

| Error | Cause | Solution |
|-------|-------|----------|
| "Puzzle size must be at least 2" | Size < 2 | Use size ≥ 2 |
| "Very large puzzles may take a long time" | Size > 100 | Warning only, will proceed |
| File permission error | Can't write to output file | Check file permissions |

---

## Performance

| Puzzle Size | Generation Time | Memory |
|-------------|-----------------|--------|
| 3×3 | < 1 ms | Negligible |
| 4×4 | < 5 ms | Negligible |
| 10×10 | < 50 ms | ~1 KB |
| 50×50 | < 500 ms | ~10 KB |
| 100×100 | < 2 s | ~40 KB |

---

## Integration with Solver

### Typical Workflow

```bash
# 1. Generate puzzle
python npuzzle-gen.py 3 -s -o test.txt

# 2. Solve puzzle
./npuzzle -f test.txt -a astar -h manhattan

# 3. Compare algorithms
./npuzzle -f test.txt --compare
```

### Automated Testing

```bash
#!/bin/bash
# test_solver.sh - Test solver with multiple puzzles

for i in {1..100}; do
    python npuzzle-gen.py 3 -s --seed $i -f compact > /tmp/puzzle.txt
    ./npuzzle -f /tmp/puzzle.txt -q
done
```

### Benchmark Script

```bash
#!/bin/bash
# benchmark.sh - Benchmark solver performance

for size in 3 4 5; do
    echo "=== ${size}x${size} puzzles ==="
    for i in {1..10}; do
        python npuzzle-gen.py $size -s --seed $i -f compact | ./npuzzle -f - -q
    done
done
```

---

## Troubleshooting

### Puzzle Always the Same

**Problem**: Same puzzle generated every time.
**Solution**: Don't use `--seed`, or use different seed values.

### Unsolvable When Solvable Requested

**Problem**: Generated puzzle marked solvable but solver says unsolvable.
**Solution**: Ensure solver uses same goal pattern as generator. Default is snail.

### Very Slow Generation

**Problem**: Large puzzles take too long.
**Solution**: Reduce `--iterations` for large puzzles. 1000 is usually sufficient.

---

## Technical Details

### Data Representation

Puzzles are represented as 1D arrays in row-major order:

```
Visual:           Array:
1 2 3             [1, 2, 3, 8, 0, 4, 7, 6, 5]
8 . 4             
7 6 5             Indices: 0  1  2  3  4  5  6  7  8
```

### Index Calculations

```python
# 2D to 1D
index = row * size + col

# 1D to 2D
row = index // size
col = index % size

# Neighbors
up    = index - size
down  = index + size
left  = index - 1
right = index + 1
```

### Inversion Counting Algorithm

```python
def count_inversions(puzzle, goal):
    goal_pos = {val: idx for idx, val in enumerate(goal)}
    inversions = 0
    for i in range(len(puzzle)):
        if puzzle[i] == 0: continue
        for j in range(i + 1, len(puzzle)):
            if puzzle[j] == 0: continue
            if goal_pos[puzzle[i]] > goal_pos[puzzle[j]]:
                inversions += 1
    return inversions
```

Time complexity: O(n²) where n = number of tiles

---

## Version History

| Version | Changes |
|---------|---------|
| 1.0 | Initial implementation |
| 2.0 | Added goal patterns, output formats, batch generation, API |

---

## See Also

- [ALGORITHMS.md](ALGORITHMS.md) - Search algorithms documentation
- [HEURISTICS.md](HEURISTICS.md) - Heuristic functions
- [SOLVABILITY.md](SOLVABILITY.md) - Solvability theory
- [README.md](../README.md) - Main project documentation
