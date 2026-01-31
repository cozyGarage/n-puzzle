# N-Puzzle Solving Algorithms: A Comprehensive Guide

## Table of Contents
1. [Introduction](#introduction)
2. [Problem Complexity](#problem-complexity)
3. [Uninformed Search Algorithms](#uninformed-search-algorithms)
4. [Informed Search Algorithms](#informed-search-algorithms)
5. [Memory-Bounded Algorithms](#memory-bounded-algorithms)
6. [Advanced Techniques](#advanced-techniques)
7. [Heuristic Functions](#heuristic-functions)
8. [Algorithm Comparison](#algorithm-comparison)
9. [Theoretical Analysis](#theoretical-analysis)

---

## Introduction

The **N-puzzle** (also known as the sliding puzzle or taquin) is a classic problem in artificial intelligence and computer science. Given an N×N grid with N²-1 numbered tiles and one empty space, the goal is to rearrange the tiles from an initial configuration to a goal configuration by sliding tiles into the empty space.

### Why N-Puzzle Matters
- **Benchmark problem**: Used to evaluate search algorithms since the 1970s
- **NP-hard for general case**: Finding optimal solutions is computationally hard
- **State space explosion**: The 3×3 puzzle has 9!/2 = 181,440 reachable states; the 4×4 has ~10¹³ states
- **Real-world applications**: Route planning, scheduling, robotics

### Goal State (Snail Pattern)
This implementation uses the **snail/spiral pattern** as the goal:

```
3-puzzle:        4-puzzle:           5-puzzle:
1  2  3          1  2  3  4          1  2  3  4  5
8  .  4          12 13 14  5         16 17 18 19  6
7  6  5          11  . 15  6         15 24  . 20  7
                 10  9  8  7         14 23 22 21  8
                                     13 12 11 10  9
```

---

## Problem Complexity

### State Space Size
| Puzzle | Grid Size | Total States | Reachable States | Optimal Solution (avg) |
|--------|-----------|--------------|------------------|------------------------|
| 3-puzzle | 3×3 | 9! = 362,880 | 181,440 | ~22 moves |
| 4-puzzle | 4×4 | 16! ≈ 2×10¹³ | ~10¹³ | ~52 moves |
| 5-puzzle | 5×5 | 25! ≈ 1.5×10²⁵ | ~7.5×10²⁴ | ~100 moves |

### Computational Complexity
- **Finding any solution**: PSPACE-complete
- **Finding optimal solution**: NP-hard
- **Solvability check**: O(N²) using inversion counting

### Branching Factor
- **Average**: ~2.67 (corners have 2 moves, edges have 3, center has 4)
- **Maximum**: 4 (when empty cell is not on boundary)

---

## Uninformed Search Algorithms

Uninformed (blind) search algorithms have no knowledge about the goal location.

### 1. Breadth-First Search (BFS)

**Concept**: Explore all nodes at depth d before moving to depth d+1.

```
Algorithm BFS(initial):
    queue ← [initial]
    visited ← {initial}
    
    while queue not empty:
        current ← queue.dequeue()
        if current is goal: return path
        
        for each neighbor of current:
            if neighbor not in visited:
                visited.add(neighbor)
                queue.enqueue(neighbor)
    
    return failure
```

| Property | Value |
|----------|-------|
| **Completeness** | Yes (will find solution if exists) |
| **Optimality** | Yes (finds shortest path when step costs are equal) |
| **Time Complexity** | O(b^d) where b=branching factor, d=depth |
| **Space Complexity** | O(b^d) - stores all nodes at current level |

**Pros**: Guarantees optimal solution
**Cons**: Extremely memory-intensive; impractical for puzzles larger than 3×3

---

### 2. Depth-First Search (DFS)

**Concept**: Explore as deep as possible before backtracking.

```
Algorithm DFS(initial, limit):
    stack ← [initial]
    
    while stack not empty:
        current ← stack.pop()
        if current is goal: return path
        if depth(current) < limit:
            for each neighbor of current:
                stack.push(neighbor)
    
    return failure
```

| Property | Value |
|----------|-------|
| **Completeness** | No (can get stuck in infinite loops without depth limit) |
| **Optimality** | No (may find suboptimal solution) |
| **Time Complexity** | O(b^m) where m=maximum depth |
| **Space Complexity** | O(bm) - only stores current path |

**Pros**: Very memory-efficient
**Cons**: May never terminate; solutions may be very long

---

### 3. Iterative Deepening Depth-First Search (IDDFS)

**Concept**: Combine BFS's completeness with DFS's space efficiency by running DFS with increasing depth limits.

```
Algorithm IDDFS(initial):
    for depth = 0 to ∞:
        result ← DLS(initial, depth)  # Depth-Limited Search
        if result ≠ cutoff:
            return result
    
Algorithm DLS(node, limit):
    if node is goal: return node
    if limit = 0: return cutoff
    
    for each neighbor of node:
        result ← DLS(neighbor, limit - 1)
        if result ≠ cutoff: return result
    
    return cutoff
```

| Property | Value |
|----------|-------|
| **Completeness** | Yes |
| **Optimality** | Yes (when step costs are uniform) |
| **Time Complexity** | O(b^d) |
| **Space Complexity** | O(bd) - linear in solution depth! |

**Pros**: Optimal, memory-efficient
**Cons**: Re-explores nodes at each iteration (overhead factor of b/(b-1))

---

### 4. Bidirectional Search

**Concept**: Search forward from initial state AND backward from goal simultaneously; meet in the middle.

```
Algorithm Bidirectional(initial, goal):
    forward_frontier ← {initial}
    backward_frontier ← {goal}
    
    while frontiers not empty:
        expand smaller frontier
        if frontiers intersect:
            return combined path
```

| Property | Value |
|----------|-------|
| **Completeness** | Yes |
| **Optimality** | Yes (with BFS) |
| **Time Complexity** | O(b^(d/2)) - exponentially better! |
| **Space Complexity** | O(b^(d/2)) |

**Pros**: Dramatically reduces search space
**Cons**: Requires reversible actions and known goal state

---

## Informed Search Algorithms

Informed (heuristic) search algorithms use problem-specific knowledge to guide the search.

### 5. Greedy Best-First Search

**Concept**: Always expand the node that appears closest to the goal (lowest h(n)).

```
Algorithm Greedy(initial):
    priority_queue ← [(h(initial), initial)]
    
    while queue not empty:
        current ← queue.extract_min()
        if current is goal: return path
        
        for each neighbor of current:
            priority ← h(neighbor)
            queue.insert((priority, neighbor))
```

| Property | Value |
|----------|-------|
| **Completeness** | No (can get stuck in loops) |
| **Optimality** | No |
| **Time Complexity** | O(b^m) worst case, but often much better |
| **Space Complexity** | O(b^m) |

**Pros**: Very fast in practice
**Cons**: May find very suboptimal solutions; can get stuck

---

### 6. A* Search ⭐ (Primary Algorithm)

**Concept**: Combine path cost g(n) with heuristic h(n) to find optimal solutions efficiently.

```
Algorithm A*(initial):
    open_set ← priority queue with initial, f = g + h
    closed_set ← {}
    g_scores ← {initial: 0}
    
    while open_set not empty:
        current ← node with lowest f in open_set
        if current is goal: return path
        
        move current from open_set to closed_set
        
        for each neighbor of current:
            if neighbor in closed_set: continue
            
            tentative_g ← g[current] + 1
            
            if neighbor not in open_set OR tentative_g < g[neighbor]:
                g[neighbor] ← tentative_g
                f[neighbor] ← g[neighbor] + h(neighbor)
                add neighbor to open_set
```

| Property | Value |
|----------|-------|
| **Completeness** | Yes (with admissible heuristic) |
| **Optimality** | Yes (with admissible heuristic) |
| **Time Complexity** | O(b^d) worst case, but typically much better |
| **Space Complexity** | O(b^d) - stores all generated nodes |

**The f(n) = g(n) + h(n) Formula**:
- **g(n)**: Actual cost from start to node n
- **h(n)**: Estimated cost from n to goal (heuristic)
- **f(n)**: Estimated total cost of path through n

**Admissibility**: h(n) must never overestimate the true cost to goal.

**Pros**: Optimal and efficient with good heuristics
**Cons**: Memory-intensive for large puzzles

---

### 7. Weighted A* (WA*)

**Concept**: Trade optimality for speed by inflating the heuristic.

```
f(n) = g(n) + w × h(n)    where w > 1
```

| w Value | Behavior |
|---------|----------|
| w = 1 | Standard A* (optimal) |
| w = 1.5 | Faster, solution ≤ 1.5× optimal |
| w = 2 | Much faster, solution ≤ 2× optimal |
| w = ∞ | Greedy search |

**Bounded Suboptimality**: Solution cost ≤ w × optimal cost

---

## Memory-Bounded Algorithms

For large puzzles, memory becomes the bottleneck. These algorithms address this.

### 8. Iterative Deepening A* (IDA*) ⭐

**Concept**: Combine A*'s heuristic guidance with IDDFS's memory efficiency.

```
Algorithm IDA*(initial):
    threshold ← h(initial)
    
    while true:
        result ← search(initial, 0, threshold)
        if result = FOUND: return path
        if result = ∞: return failure
        threshold ← result  # Minimum f-value that exceeded threshold

Algorithm search(node, g, threshold):
    f ← g + h(node)
    if f > threshold: return f
    if node is goal: return FOUND
    
    min_threshold ← ∞
    for each neighbor of node:
        result ← search(neighbor, g + 1, threshold)
        if result = FOUND: return FOUND
        min_threshold ← min(min_threshold, result)
    
    return min_threshold
```

| Property | Value |
|----------|-------|
| **Completeness** | Yes |
| **Optimality** | Yes (with admissible heuristic) |
| **Time Complexity** | Depends on heuristic quality |
| **Space Complexity** | O(bd) - linear! |

**Pros**: Optimal with minimal memory; can solve much larger puzzles
**Cons**: Re-explores nodes; sensitive to heuristic quality

**IDA* is the preferred algorithm for N-puzzle when N ≥ 4**

---

### 9. Recursive Best-First Search (RBFS)

**Concept**: Simulate A* with linear space using recursion and backtracking.

```
Algorithm RBFS(node, f_limit):
    if node is goal: return SUCCESS
    
    successors ← expand(node)
    if successors is empty: return FAILURE, ∞
    
    for each s in successors:
        s.f ← max(g(s) + h(s), node.f)
    
    while true:
        best ← successor with lowest f
        if best.f > f_limit: return FAILURE, best.f
        
        second_best ← second lowest f (or ∞)
        result, best.f ← RBFS(best, min(f_limit, second_best))
        if result ≠ FAILURE: return result
```

| Property | Value |
|----------|-------|
| **Completeness** | Yes |
| **Optimality** | Yes |
| **Time Complexity** | Exponential, but better than IDA* |
| **Space Complexity** | O(bd) |

**Pros**: Less re-expansion than IDA*
**Cons**: Complex implementation; overhead from recursion

---

### 10. Simplified Memory-Bounded A* (SMA*)

**Concept**: Run A* but drop least-promising nodes when memory is full.

```
Algorithm SMA*(initial, memory_limit):
    open_set ← [initial]
    
    while open_set not empty:
        if goal in open_set: return path
        
        best ← node with lowest f in open_set
        
        if |open_set| = memory_limit:
            worst ← node with highest f
            backup f(worst) to parent
            remove worst from open_set
        
        successor ← next child of best
        if successor not already in open_set:
            add successor to open_set
```

| Property | Value |
|----------|-------|
| **Completeness** | Yes (if solution reachable within memory) |
| **Optimality** | Yes (if solution fits in memory) |
| **Time Complexity** | Can be very slow with thrashing |
| **Space Complexity** | O(memory_limit) |

---

## Advanced Techniques

### 11. Pattern Databases (PDB)

**Concept**: Precompute optimal distances for subproblems; use as heuristic.

**Example for 4-puzzle**:
1. Split tiles into disjoint groups: {1,2,3,4,5,6,7,8} and {9,10,11,12,13,14,15}
2. Precompute optimal moves for each group pattern
3. Store in lookup tables (databases)
4. Heuristic = sum of pattern database lookups

| Pattern DB | States | Memory | Improvement |
|------------|--------|--------|-------------|
| 6-tile | 57 million | ~200 MB | 10-100× faster |
| 7-tile | 518 million | ~2 GB | 100-1000× faster |
| 8-tile | 4 billion | ~16 GB | Very powerful |

**Additive PDBs**: Sum of disjoint pattern heuristics is admissible!

---

### 12. Frontier Search

**Concept**: Only store the frontier, not the closed set; reconstruct path differently.

**Memory Savings**: From O(states_explored) to O(frontier_size)

---

## Heuristic Functions

The choice of heuristic dramatically affects search performance.

### Comparison of Heuristics

| Heuristic | Formula | Admissible | Dominates |
|-----------|---------|------------|-----------|
| **h₀ (Zero)** | h(n) = 0 | Yes | Nothing |
| **h₁ (Misplaced Tiles)** | Count of tiles not in goal position | Yes | h₀ |
| **h₂ (Manhattan Distance)** | Σ |current_pos - goal_pos| for each tile | Yes | h₁ |
| **h₃ (Linear Conflict)** | h₂ + 2×conflicts | Yes | h₂ |
| **h₄ (Pattern Database)** | Lookup precomputed values | Yes | h₃ |

### Dominance Relationship
If h₂(n) ≥ h₁(n) for all n, then h₂ **dominates** h₁.

**Theorem**: A* with a dominant heuristic expands fewer nodes.

### Detailed Heuristic Explanations

#### Manhattan Distance
```
For each tile t at position (r, c) with goal position (gr, gc):
    distance += |r - gr| + |c - gc|
```

**Why Admissible**: Each tile must move at least this many times; no overestimation.

#### Linear Conflict
```
Manhattan Distance + 2 × (row conflicts + column conflicts)

A conflict occurs when:
- Two tiles are in their goal row/column
- They are in reversed order relative to goal
- They must "pass" each other to reach goal positions
```

**Why Admissible**: Each conflict requires one tile to move out and back (2 extra moves minimum).

#### Walking Distance (Advanced)
Considers both row and column movements simultaneously using a more complex pattern.

---

## Algorithm Comparison

### Theoretical Comparison

| Algorithm | Complete | Optimal | Time | Space |
|-----------|----------|---------|------|-------|
| BFS | ✓ | ✓ | O(b^d) | O(b^d) |
| DFS | ✗ | ✗ | O(b^m) | O(bm) |
| IDDFS | ✓ | ✓ | O(b^d) | O(bd) |
| Greedy | ✗ | ✗ | O(b^m) | O(b^m) |
| A* | ✓ | ✓ | O(b^d) | O(b^d) |
| IDA* | ✓ | ✓ | Varies | O(bd) |
| RBFS | ✓ | ✓ | Varies | O(bd) |

### Practical Performance (3-puzzle, average case)

| Algorithm | Nodes Expanded | Memory (KB) | Time (ms) |
|-----------|----------------|-------------|-----------|
| BFS | ~100,000 | ~10,000 | ~100 |
| A* + Misplaced | ~500 | ~50 | ~5 |
| A* + Manhattan | ~50 | ~10 | ~1 |
| A* + Linear Conflict | ~30 | ~8 | ~1 |
| IDA* + Manhattan | ~100 | ~1 | ~2 |

### Practical Performance (4-puzzle, random instance)

| Algorithm | Nodes Expanded | Memory (MB) | Time (s) |
|-----------|----------------|-------------|----------|
| BFS | Infeasible | Infeasible | Infeasible |
| A* + Manhattan | ~100,000 | ~100 | ~1 |
| A* + Linear Conflict | ~10,000 | ~10 | ~0.1 |
| IDA* + Linear Conflict | ~50,000 | ~0.1 | ~0.5 |
| A* + Pattern DB | ~100 | ~200 | ~0.001 |

---

## Theoretical Analysis

### Why A* is Optimal with Admissible Heuristics

**Theorem**: A* with an admissible heuristic always finds an optimal solution.

**Proof Sketch**:
1. Suppose A* returns a suboptimal path to goal G with cost C
2. There must be an optimal path through some node n on the frontier
3. Since h is admissible: f(n) = g(n) + h(n) ≤ g(n) + h*(n) = g*(G) < C
4. But A* should have expanded n before G (contradiction)

### Effective Branching Factor

The **effective branching factor b*** satisfies:
```
N = 1 + b* + (b*)² + ... + (b*)^d
```
where N is nodes expanded and d is solution depth.

**Ideal**: b* close to 1 (heuristic almost perfectly guides search)
**Typical for A* + Manhattan on 4-puzzle**: b* ≈ 1.3

### NP-Hardness of Optimal N-Puzzle

The problem of determining the minimum number of moves is NP-hard for general N-puzzles. This was proven by Ratner and Warmuth (1990).

---

## References

1. Hart, P. E., Nilsson, N. J., & Raphael, B. (1968). A Formal Basis for the Heuristic Determination of Minimum Cost Paths.
2. Korf, R. E. (1985). Depth-first iterative-deepening: An optimal admissible tree search.
3. Korf, R. E., & Felner, A. (2002). Disjoint pattern database heuristics.
4. Ratner, D., & Warmuth, M. K. (1990). Finding a shortest solution for the N×N extension of the 15-puzzle is intractable.
5. Russell, S., & Norvig, P. (2020). Artificial Intelligence: A Modern Approach (4th ed.).

---

## Implemented in This Project

| Algorithm | Status | File |
|-----------|--------|------|
| A* | ✓ Implemented | solver.cpp |
| Uniform-Cost Search | ✓ Implemented | solver.cpp |
| Greedy Best-First | ✓ Implemented | solver.cpp |
| IDA* | ✓ Implemented | solver.cpp |
| BFS | ✓ Implemented | solver.cpp |
| IDDFS | ✓ Implemented | solver.cpp |
| Bidirectional | Planned | - |
| Pattern Databases | Planned | - |

Run comparisons with: `./npuzzle -r 3 --compare`
