#include "heuristics.hpp"
#include <cmath>
#include <algorithm>

// Static members
std::unordered_map<uint8_t, std::pair<int, int>> Heuristics::goalPositions_;
int Heuristics::size_ = 0;
bool Heuristics::initialized_ = false;

void Heuristics::initialize(int size) {
    if (initialized_ && size_ == size) {
        return;
    }
    
    size_ = size;
    goalPositions_.clear();
    
    // Generate goal board to find target positions
    Puzzle goal = Puzzle::generateGoal(size);
    const auto& board = goal.getBoard();
    
    for (int i = 0; i < size * size; ++i) {
        int row = i / size;
        int col = i % size;
        goalPositions_[board[i]] = {row, col};
    }
    
    initialized_ = true;
}

// ==================== MANHATTAN DISTANCE ====================
// Sum of the distances (horizontal + vertical) of each tile from its goal position
// This is admissible because each tile must move at least this many times
int Heuristics::manhattanDistance(const Puzzle& puzzle) {
    if (!initialized_ || size_ != puzzle.getSize()) {
        initialize(puzzle.getSize());
    }
    
    int distance = 0;
    const auto& board = puzzle.getBoard();
    int size = puzzle.getSize();
    
    for (int i = 0; i < size * size; ++i) {
        uint8_t tile = board[i];
        if (tile == 0) continue; // Skip empty tile
        
        int currentRow = i / size;
        int currentCol = i % size;
        auto [goalRow, goalCol] = goalPositions_[tile];
        
        distance += std::abs(currentRow - goalRow) + std::abs(currentCol - goalCol);
    }
    
    return distance;
}

// ==================== LINEAR CONFLICT ====================
// Manhattan distance + 2 * number of linear conflicts
// A linear conflict occurs when two tiles are in their goal row/column
// but in wrong order, requiring one to move out of the way
// This is admissible: we add 2 for each conflict (minimum moves to resolve)
int Heuristics::rowConflict(const Puzzle& puzzle) {
    if (!initialized_ || size_ != puzzle.getSize()) {
        initialize(puzzle.getSize());
    }
    
    int conflicts = 0;
    const auto& board = puzzle.getBoard();
    int size = puzzle.getSize();
    
    for (int row = 0; row < size; ++row) {
        for (int i = 0; i < size; ++i) {
            uint8_t tileI = board[row * size + i];
            if (tileI == 0) continue;
            
            auto [goalRowI, goalColI] = goalPositions_[tileI];
            if (goalRowI != row) continue; // Not in goal row
            
            for (int j = i + 1; j < size; ++j) {
                uint8_t tileJ = board[row * size + j];
                if (tileJ == 0) continue;
                
                auto [goalRowJ, goalColJ] = goalPositions_[tileJ];
                if (goalRowJ != row) continue; // Not in goal row
                
                // Both tiles are in their goal row
                // Conflict if they need to swap positions
                if (goalColI > goalColJ) {
                    conflicts++;
                }
            }
        }
    }
    
    return conflicts;
}

int Heuristics::colConflict(const Puzzle& puzzle) {
    if (!initialized_ || size_ != puzzle.getSize()) {
        initialize(puzzle.getSize());
    }
    
    int conflicts = 0;
    const auto& board = puzzle.getBoard();
    int size = puzzle.getSize();
    
    for (int col = 0; col < size; ++col) {
        for (int i = 0; i < size; ++i) {
            uint8_t tileI = board[i * size + col];
            if (tileI == 0) continue;
            
            auto [goalRowI, goalColI] = goalPositions_[tileI];
            if (goalColI != col) continue; // Not in goal column
            
            for (int j = i + 1; j < size; ++j) {
                uint8_t tileJ = board[j * size + col];
                if (tileJ == 0) continue;
                
                auto [goalRowJ, goalColJ] = goalPositions_[tileJ];
                if (goalColJ != col) continue; // Not in goal column
                
                // Both tiles are in their goal column
                // Conflict if they need to swap positions
                if (goalRowI > goalRowJ) {
                    conflicts++;
                }
            }
        }
    }
    
    return conflicts;
}

int Heuristics::linearConflict(const Puzzle& puzzle) {
    int manhattan = manhattanDistance(puzzle);
    int conflicts = rowConflict(puzzle) + colConflict(puzzle);
    return manhattan + 2 * conflicts;
}

// ==================== MISPLACED TILES ====================
// Count of tiles not in their goal position
// Admissible: each misplaced tile needs at least 1 move
int Heuristics::misplacedTiles(const Puzzle& puzzle) {
    if (!initialized_ || size_ != puzzle.getSize()) {
        initialize(puzzle.getSize());
    }
    
    int count = 0;
    const auto& board = puzzle.getBoard();
    int size = puzzle.getSize();
    
    for (int i = 0; i < size * size; ++i) {
        uint8_t tile = board[i];
        if (tile == 0) continue; // Skip empty tile
        
        int currentRow = i / size;
        int currentCol = i % size;
        auto [goalRow, goalCol] = goalPositions_[tile];
        
        if (currentRow != goalRow || currentCol != goalCol) {
            count++;
        }
    }
    
    return count;
}

// ==================== ZERO HEURISTIC ====================
// Returns 0 for uniform-cost search
int Heuristics::zeroHeuristic(const Puzzle& puzzle) {
    (void)puzzle; // Unused
    return 0;
}

HeuristicFunc Heuristics::getHeuristic(const std::string& name) {
    if (name == "manhattan" || name == "m") {
        return manhattanDistance;
    } else if (name == "linear" || name == "lc" || name == "linear-conflict") {
        return linearConflict;
    } else if (name == "misplaced" || name == "hamming" || name == "h") {
        return misplacedTiles;
    } else if (name == "zero" || name == "uniform") {
        return zeroHeuristic;
    }
    
    throw std::runtime_error("Unknown heuristic: " + name + 
                             "\nAvailable: manhattan, linear, misplaced, zero");
}

std::vector<std::string> Heuristics::getAvailableHeuristics() {
    return {"manhattan", "linear-conflict", "misplaced", "zero"};
}
