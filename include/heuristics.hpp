#ifndef HEURISTICS_HPP
#define HEURISTICS_HPP

#include "puzzle.hpp"
#include <functional>
#include <string>
#include <unordered_map>

// Heuristic function type
using HeuristicFunc = std::function<int(const Puzzle&)>;

class Heuristics {
public:
    // Initialize heuristics with goal state information
    static void initialize(int size);
    
    // ==================== HEURISTIC FUNCTIONS ====================
    
    // 1. Manhattan Distance (mandatory) - sum of distances of each tile from goal
    // Admissible: never overestimates the actual cost
    static int manhattanDistance(const Puzzle& puzzle);
    
    // 2. Linear Conflict - Manhattan + 2 * conflicts
    // Admissible: adds 2 for each pair of tiles in same row/col that must pass each other
    static int linearConflict(const Puzzle& puzzle);
    
    // 3. Misplaced Tiles (Hamming distance) - count of tiles not in goal position
    // Admissible: each misplaced tile needs at least 1 move
    static int misplacedTiles(const Puzzle& puzzle);
    
    // 4. Zero heuristic for uniform-cost search
    static int zeroHeuristic(const Puzzle& puzzle);
    
    // Get heuristic by name
    static HeuristicFunc getHeuristic(const std::string& name);
    
    // Get list of available heuristics
    static std::vector<std::string> getAvailableHeuristics();
    
private:
    // Cache goal positions for fast lookup
    // goalPositions_[tile] = {row, col}
    static std::unordered_map<uint8_t, std::pair<int, int>> goalPositions_;
    static int size_;
    static bool initialized_;
    
    // Helper for linear conflict
    static int rowConflict(const Puzzle& puzzle);
    static int colConflict(const Puzzle& puzzle);
};

#endif // HEURISTICS_HPP
