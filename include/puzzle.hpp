#ifndef PUZZLE_HPP
#define PUZZLE_HPP

#include <vector>
#include <string>
#include <cstdint>
#include <functional>

class Puzzle {
public:
    using Board = std::vector<uint8_t>;
    
    Puzzle(int size);
    Puzzle(const Board& board, int size);
    Puzzle(const Puzzle& other) = default;
    Puzzle& operator=(const Puzzle& other) = default;
    
    // Getters
    int getSize() const { return size_; }
    const Board& getBoard() const { return board_; }
    int getEmptyPos() const { return emptyPos_; }
    uint8_t at(int row, int col) const { return board_[row * size_ + col]; }
    
    // Generate the goal state (snail/spiral pattern)
    static Puzzle generateGoal(int size);
    
    // Generate a random solvable puzzle
    static Puzzle generateRandom(int size);
    
    // Check if this puzzle is solvable to reach the goal
    bool isSolvable() const;
    
    // Get all valid neighbor states (after one move)
    std::vector<Puzzle> getNeighbors() const;
    
    // Check if this is the goal state
    bool isGoal() const;
    
    // Comparison operators
    bool operator==(const Puzzle& other) const;
    bool operator!=(const Puzzle& other) const { return !(*this == other); }
    
    // For priority queue (less priority = higher in queue for min-heap)
    bool operator<(const Puzzle& other) const;
    bool operator>(const Puzzle& other) const;
    
    // Hash function for unordered containers
    size_t hash() const;
    
    // String representation
    std::string toString() const;
    
    // Parse from file
    static Puzzle fromFile(const std::string& filename);
    
    // Get the move direction that led to this state (for solution output)
    std::string getMoveDirection(const Puzzle& previous) const;
    
private:
    Board board_;
    int size_;
    int emptyPos_;
    
    void findEmptyPos();
    int countInversions() const;
    int getEmptyRowFromBottom() const;
    
    // Goal state cache
    static Board goalBoard_;
    static int goalSize_;
    static void generateGoalBoard(int size);
};

// Hash functor for use with unordered containers
struct PuzzleHash {
    size_t operator()(const Puzzle& p) const {
        return p.hash();
    }
};

#endif // PUZZLE_HPP
