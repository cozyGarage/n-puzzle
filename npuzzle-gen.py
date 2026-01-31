#!/usr/bin/env python3
"""
N-Puzzle Generator
==================

A robust puzzle generator for the N-puzzle (sliding puzzle) problem.
Generates random puzzle configurations with configurable parameters.

Features:
- Generate solvable or unsolvable puzzles
- Multiple goal patterns (snail/spiral, row-major, column-major)
- Configurable difficulty through iteration count
- Batch generation mode
- Solvability verification
- Multiple output formats (standard, compact, JSON)
- Seed support for reproducible puzzles

Author: N-Puzzle Educational Project
License: Educational Use
"""

import sys
import argparse
import random
import json
from typing import List, Tuple, Optional
from enum import Enum


class GoalPattern(Enum):
    """Goal state patterns for the puzzle."""
    SNAIL = "snail"           # Spiral pattern (default)
    ROW_MAJOR = "row"         # Left-to-right, top-to-bottom
    COLUMN_MAJOR = "column"   # Top-to-bottom, left-to-right


class OutputFormat(Enum):
    """Output format options."""
    STANDARD = "standard"     # Human-readable with comments
    COMPACT = "compact"       # Minimal format for piping
    JSON = "json"            # JSON format for programmatic use


def make_goal_snail(size: int) -> List[int]:
    """
    Generate goal state in snail/spiral pattern.
    
    For a 3x3 puzzle:
        1 2 3
        8 . 4
        7 6 5
    
    Args:
        size: The puzzle dimension (N for NxN puzzle)
    
    Returns:
        List of tile values in row-major order
    """
    total = size * size
    puzzle = [-1] * total
    
    cur = 1
    x, y = 0, 0
    dx, dy = 1, 0  # Start moving right
    
    while True:
        puzzle[y * size + x] = cur
        
        if cur == 0:
            break
            
        cur += 1
        if cur == total:
            cur = 0  # Last position is empty (0)
        
        # Check if we need to turn
        next_x, next_y = x + dx, y + dy
        
        # Turn if we hit boundary or already filled cell
        if (next_x < 0 or next_x >= size or 
            next_y < 0 or next_y >= size or 
            puzzle[next_y * size + next_x] != -1):
            # Rotate 90 degrees clockwise: (dx,dy) -> (dy,-dx) for clockwise
            # But for snail we go: right -> down -> left -> up
            dx, dy = dy, -dx
            if dy == -1:  # Correcting the rotation
                dx, dy = 0, 1
            elif dx == -1:
                dx, dy = 0, -1
            elif dy == 1:
                dx, dy = -1, 0
            else:
                dx, dy = 1, 0
            
            next_x, next_y = x + dx, y + dy
        
        x, y = next_x, next_y
    
    return puzzle


def make_goal_snail_v2(size: int) -> List[int]:
    """
    Alternative implementation of snail pattern using boundary tracking.
    More robust and easier to understand.
    """
    total = size * size
    puzzle = [0] * total
    
    top, bottom, left, right = 0, size - 1, 0, size - 1
    num = 1
    
    while top <= bottom and left <= right and num < total:
        # Move right
        for col in range(left, right + 1):
            if num < total:
                puzzle[top * size + col] = num
                num += 1
        top += 1
        
        # Move down
        for row in range(top, bottom + 1):
            if num < total:
                puzzle[row * size + right] = num
                num += 1
        right -= 1
        
        # Move left
        for col in range(right, left - 1, -1):
            if num < total:
                puzzle[bottom * size + col] = num
                num += 1
        bottom -= 1
        
        # Move up
        for row in range(bottom, top - 1, -1):
            if num < total:
                puzzle[row * size + left] = num
                num += 1
        left += 1
    
    # The remaining cell is 0 (empty)
    return puzzle


def make_goal_row_major(size: int) -> List[int]:
    """
    Generate goal state in row-major pattern.
    
    For a 3x3 puzzle:
        1 2 3
        4 5 6
        7 8 .
    
    Args:
        size: The puzzle dimension
    
    Returns:
        List of tile values in row-major order
    """
    total = size * size
    return list(range(1, total)) + [0]


def make_goal_column_major(size: int) -> List[int]:
    """
    Generate goal state in column-major pattern.
    
    For a 3x3 puzzle:
        1 4 7
        2 5 8
        3 6 .
    
    Args:
        size: The puzzle dimension
    
    Returns:
        List of tile values in row-major order
    """
    total = size * size
    puzzle = [0] * total
    num = 1
    
    for col in range(size):
        for row in range(size):
            if num < total:
                puzzle[row * size + col] = num
                num += 1
    
    # Last position is 0
    return puzzle


def make_goal(size: int, pattern: GoalPattern = GoalPattern.SNAIL) -> List[int]:
    """
    Generate the goal state for the puzzle.
    
    Args:
        size: The puzzle dimension
        pattern: The goal pattern to use
    
    Returns:
        List of tile values representing the goal state
    """
    if pattern == GoalPattern.SNAIL:
        return make_goal_snail_v2(size)
    elif pattern == GoalPattern.ROW_MAJOR:
        return make_goal_row_major(size)
    elif pattern == GoalPattern.COLUMN_MAJOR:
        return make_goal_column_major(size)
    else:
        raise ValueError(f"Unknown pattern: {pattern}")


def get_neighbors(idx: int, size: int) -> List[int]:
    """
    Get valid neighbor indices for a given position.
    
    Args:
        idx: Current position index
        size: Puzzle dimension
    
    Returns:
        List of valid neighbor indices
    """
    neighbors = []
    row, col = idx // size, idx % size
    
    if col > 0:           # Can move left
        neighbors.append(idx - 1)
    if col < size - 1:    # Can move right
        neighbors.append(idx + 1)
    if row > 0:           # Can move up
        neighbors.append(idx - size)
    if row < size - 1:    # Can move down
        neighbors.append(idx + size)
    
    return neighbors


def shuffle_puzzle(puzzle: List[int], size: int, iterations: int) -> List[int]:
    """
    Shuffle the puzzle by making random valid moves.
    
    This ensures the puzzle is always solvable (if starting from goal state)
    because we only make legal moves.
    
    Args:
        puzzle: The starting puzzle state (usually goal state)
        size: Puzzle dimension
        iterations: Number of random moves to make
    
    Returns:
        Shuffled puzzle
    """
    puzzle = puzzle.copy()
    empty_idx = puzzle.index(0)
    prev_idx = -1  # Track previous position to avoid immediate backtrack
    
    for _ in range(iterations):
        neighbors = get_neighbors(empty_idx, size)
        
        # Avoid immediately going back (makes shuffling more effective)
        if prev_idx in neighbors and len(neighbors) > 1:
            neighbors.remove(prev_idx)
        
        # Pick random neighbor to swap with
        swap_idx = random.choice(neighbors)
        
        # Swap
        puzzle[empty_idx], puzzle[swap_idx] = puzzle[swap_idx], puzzle[empty_idx]
        prev_idx = empty_idx
        empty_idx = swap_idx
    
    return puzzle


def count_inversions(puzzle: List[int], goal: List[int]) -> int:
    """
    Count the number of inversions relative to the goal state.
    
    An inversion is a pair (a, b) where a appears before b in the puzzle
    but a should appear after b in the goal state.
    
    Args:
        puzzle: Current puzzle state
        goal: Goal puzzle state
    
    Returns:
        Number of inversions
    """
    # Create mapping from tile value to goal position
    goal_pos = {val: idx for idx, val in enumerate(goal)}
    
    # Count inversions
    inversions = 0
    size = len(puzzle)
    
    for i in range(size):
        if puzzle[i] == 0:
            continue
        for j in range(i + 1, size):
            if puzzle[j] == 0:
                continue
            # Inversion if goal_pos[puzzle[i]] > goal_pos[puzzle[j]]
            if goal_pos[puzzle[i]] > goal_pos[puzzle[j]]:
                inversions += 1
    
    return inversions


def is_solvable(puzzle: List[int], size: int, goal: List[int]) -> bool:
    """
    Check if the puzzle is solvable to reach the goal state.
    
    For odd-sized puzzles: solvable if inversions is even.
    For even-sized puzzles: solvable if (inversions + blank_row_distance) is even.
    
    Args:
        puzzle: Current puzzle state
        size: Puzzle dimension
        goal: Goal puzzle state
    
    Returns:
        True if puzzle is solvable
    """
    inversions = count_inversions(puzzle, goal)
    
    # Find blank positions
    puzzle_blank_idx = puzzle.index(0)
    goal_blank_idx = goal.index(0)
    
    puzzle_blank_row = puzzle_blank_idx // size
    goal_blank_row = goal_blank_idx // size
    blank_row_distance = abs(puzzle_blank_row - goal_blank_row)
    
    if size % 2 == 1:
        # Odd grid: solvable if inversions is even
        return inversions % 2 == 0
    else:
        # Even grid: solvable if (inversions + blank_row_distance) is even
        return (inversions + blank_row_distance) % 2 == 0


def make_unsolvable(puzzle: List[int], size: int) -> List[int]:
    """
    Make a solvable puzzle unsolvable by swapping two non-empty tiles.
    
    This changes the parity of inversions.
    
    Args:
        puzzle: A solvable puzzle
        size: Puzzle dimension
    
    Returns:
        Unsolvable puzzle
    """
    puzzle = puzzle.copy()
    
    # Find two non-empty adjacent tiles to swap
    for i in range(len(puzzle) - 1):
        if puzzle[i] != 0 and puzzle[i + 1] != 0:
            puzzle[i], puzzle[i + 1] = puzzle[i + 1], puzzle[i]
            return puzzle
    
    # Fallback: swap first two non-empty tiles
    non_empty = [i for i, v in enumerate(puzzle) if v != 0]
    if len(non_empty) >= 2:
        i, j = non_empty[0], non_empty[1]
        puzzle[i], puzzle[j] = puzzle[j], puzzle[i]
    
    return puzzle


def generate_puzzle(
    size: int,
    solvable: Optional[bool] = None,
    iterations: int = 10000,
    pattern: GoalPattern = GoalPattern.SNAIL,
    seed: Optional[int] = None
) -> Tuple[List[int], bool, List[int]]:
    """
    Generate a random puzzle.
    
    Args:
        size: Puzzle dimension (N for NxN)
        solvable: True for solvable, False for unsolvable, None for random
        iterations: Number of shuffle moves (higher = more scrambled)
        pattern: Goal pattern to use
        seed: Random seed for reproducibility
    
    Returns:
        Tuple of (puzzle, is_solvable, goal_state)
    """
    if seed is not None:
        random.seed(seed)
    
    goal = make_goal(size, pattern)
    puzzle = shuffle_puzzle(goal, size, iterations)
    
    # Determine solvability
    if solvable is None:
        make_solv = random.choice([True, False])
    else:
        make_solv = solvable
    
    # Shuffled puzzle is always solvable (we only made valid moves)
    # If we want unsolvable, break it
    if not make_solv:
        puzzle = make_unsolvable(puzzle, size)
        actually_solvable = False
    else:
        actually_solvable = True
    
    # Verify solvability (for debugging/validation)
    verified = is_solvable(puzzle, size, goal)
    if verified != actually_solvable:
        # This shouldn't happen, but handle it gracefully
        print(f"Warning: Solvability mismatch. Expected {actually_solvable}, got {verified}", 
              file=sys.stderr)
    
    return puzzle, actually_solvable, goal


def format_puzzle_standard(
    puzzle: List[int], 
    size: int, 
    is_solvable: bool,
    include_comments: bool = True
) -> str:
    """Format puzzle in standard human-readable format."""
    lines = []
    
    if include_comments:
        lines.append(f"# This puzzle is {'solvable' if is_solvable else 'unsolvable'}")
        lines.append(f"# Size: {size}x{size}")
        lines.append("")
    
    lines.append(str(size))
    
    # Calculate width for alignment
    max_val = size * size - 1
    width = len(str(max_val))
    
    for row in range(size):
        row_tiles = puzzle[row * size : (row + 1) * size]
        row_str = " ".join(str(tile).rjust(width) for tile in row_tiles)
        lines.append(row_str)
    
    return "\n".join(lines)


def format_puzzle_compact(puzzle: List[int], size: int) -> str:
    """Format puzzle in minimal compact format."""
    lines = [str(size)]
    for row in range(size):
        row_tiles = puzzle[row * size : (row + 1) * size]
        lines.append(" ".join(map(str, row_tiles)))
    return "\n".join(lines)


def format_puzzle_json(
    puzzle: List[int], 
    size: int, 
    is_solvable: bool,
    goal: List[int]
) -> str:
    """Format puzzle as JSON."""
    data = {
        "size": size,
        "solvable": is_solvable,
        "puzzle": puzzle,
        "goal": goal,
        "puzzle_2d": [puzzle[i * size : (i + 1) * size] for i in range(size)],
        "goal_2d": [goal[i * size : (i + 1) * size] for i in range(size)]
    }
    return json.dumps(data, indent=2)


def format_puzzle(
    puzzle: List[int],
    size: int,
    is_solvable: bool,
    goal: List[int],
    format_type: OutputFormat
) -> str:
    """Format puzzle according to the specified format."""
    if format_type == OutputFormat.STANDARD:
        return format_puzzle_standard(puzzle, size, is_solvable)
    elif format_type == OutputFormat.COMPACT:
        return format_puzzle_compact(puzzle, size)
    elif format_type == OutputFormat.JSON:
        return format_puzzle_json(puzzle, size, is_solvable, goal)
    else:
        raise ValueError(f"Unknown format: {format_type}")


def print_goal_state(size: int, pattern: GoalPattern):
    """Print the goal state for reference."""
    goal = make_goal(size, pattern)
    print(f"\nGoal state ({pattern.value} pattern):")
    
    max_val = size * size - 1
    width = len(str(max_val))
    
    for row in range(size):
        row_tiles = goal[row * size : (row + 1) * size]
        row_strs = []
        for tile in row_tiles:
            if tile == 0:
                row_strs.append(".".rjust(width))
            else:
                row_strs.append(str(tile).rjust(width))
        print(" ".join(row_strs))
    print()


def main():
    """Main entry point for the puzzle generator."""
    parser = argparse.ArgumentParser(
        description="N-Puzzle Generator - Generate random sliding puzzles",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="""
Examples:
  %(prog)s 3                      Generate random 3x3 puzzle
  %(prog)s 4 -s                   Generate solvable 4x4 puzzle
  %(prog)s 3 -u                   Generate unsolvable 3x3 puzzle
  %(prog)s 5 -i 50000             Generate heavily scrambled 5x5
  %(prog)s 3 --seed 42            Generate reproducible puzzle
  %(prog)s 4 -f json              Output as JSON
  %(prog)s 3 -n 10 -s             Generate 10 solvable puzzles
  %(prog)s 3 --show-goal          Show the goal state

Goal Patterns:
  snail   - Spiral pattern (1,2,3... going clockwise, 0 in center-ish)
  row     - Row-major (1,2,3,4,5,6,7,8,0)
  column  - Column-major (1,4,7,2,5,8,3,6,0)
"""
    )
    
    # Required arguments
    parser.add_argument(
        "size", 
        type=int, 
        help="Size of puzzle (N for NxN grid). Must be >= 2."
    )
    
    # Solvability options
    solv_group = parser.add_mutually_exclusive_group()
    solv_group.add_argument(
        "-s", "--solvable",
        action="store_true",
        default=False,
        help="Generate a solvable puzzle"
    )
    solv_group.add_argument(
        "-u", "--unsolvable",
        action="store_true",
        default=False,
        help="Generate an unsolvable puzzle"
    )
    
    # Generation options
    parser.add_argument(
        "-i", "--iterations",
        type=int,
        default=10000,
        help="Number of shuffle moves (default: 10000). Higher = more scrambled."
    )
    parser.add_argument(
        "--seed",
        type=int,
        default=None,
        help="Random seed for reproducible puzzles"
    )
    parser.add_argument(
        "-p", "--pattern",
        type=str,
        choices=["snail", "row", "column"],
        default="snail",
        help="Goal pattern (default: snail)"
    )
    
    # Output options
    parser.add_argument(
        "-f", "--format",
        type=str,
        choices=["standard", "compact", "json"],
        default="standard",
        help="Output format (default: standard)"
    )
    parser.add_argument(
        "-o", "--output",
        type=str,
        default=None,
        help="Output file (default: stdout)"
    )
    parser.add_argument(
        "-n", "--count",
        type=int,
        default=1,
        help="Number of puzzles to generate (default: 1)"
    )
    parser.add_argument(
        "--show-goal",
        action="store_true",
        help="Show the goal state and exit"
    )
    parser.add_argument(
        "-q", "--quiet",
        action="store_true",
        help="Suppress comments in output"
    )
    
    args = parser.parse_args()
    
    # Validate size
    if args.size < 2:
        print("Error: Puzzle size must be at least 2.", file=sys.stderr)
        sys.exit(1)
    
    if args.size > 100:
        print("Warning: Very large puzzles may take a long time to generate.", 
              file=sys.stderr)
    
    # Parse pattern
    pattern = GoalPattern(args.pattern)
    
    # Show goal and exit if requested
    if args.show_goal:
        print_goal_state(args.size, pattern)
        sys.exit(0)
    
    # Determine solvability
    if args.solvable:
        solvable = True
    elif args.unsolvable:
        solvable = False
    else:
        solvable = None  # Random
    
    # Parse format
    output_format = OutputFormat(args.format)
    
    # Generate puzzles
    outputs = []
    
    for i in range(args.count):
        # Use seed + i for batch generation with reproducibility
        seed = args.seed + i if args.seed is not None else None
        
        puzzle, is_solv, goal = generate_puzzle(
            size=args.size,
            solvable=solvable,
            iterations=args.iterations,
            pattern=pattern,
            seed=seed
        )
        
        if output_format == OutputFormat.JSON and args.count > 1:
            # For multiple JSON outputs, collect in array
            outputs.append({
                "index": i,
                "size": args.size,
                "solvable": is_solv,
                "puzzle": puzzle,
                "goal": goal
            })
        else:
            output = format_puzzle(puzzle, args.size, is_solv, goal, output_format)
            
            if args.count > 1 and output_format != OutputFormat.JSON:
                if not args.quiet:
                    print(f"# Puzzle {i + 1}/{args.count}")
            
            if args.output:
                # Append to file for multiple puzzles
                mode = 'w' if i == 0 else 'a'
                with open(args.output, mode) as f:
                    if i > 0:
                        f.write("\n\n")
                    f.write(output)
            else:
                if i > 0:
                    print("\n")
                print(output)
    
    # Output collected JSON array
    if output_format == OutputFormat.JSON and args.count > 1:
        json_output = json.dumps(outputs, indent=2)
        if args.output:
            with open(args.output, 'w') as f:
                f.write(json_output)
        else:
            print(json_output)
    
    if args.output:
        print(f"Generated {args.count} puzzle(s) to {args.output}", file=sys.stderr)


if __name__ == "__main__":
    main()

