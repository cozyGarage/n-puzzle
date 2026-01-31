#include "puzzle.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <random>
#include <cmath>
#include <iomanip>

// Static members
Puzzle::Board Puzzle::goalBoard_;
int Puzzle::goalSize_ = 0;

Puzzle::Puzzle(int size) : size_(size), emptyPos_(-1) {
    board_.resize(size * size);
    for (int i = 0; i < size * size; ++i) {
        board_[i] = i;
    }
    findEmptyPos();
}

Puzzle::Puzzle(const Board& board, int size) : board_(board), size_(size), emptyPos_(-1) {
    if (board.size() != static_cast<size_t>(size * size)) {
        throw std::invalid_argument("Board size doesn't match dimension");
    }
    findEmptyPos();
}

void Puzzle::findEmptyPos() {
    for (size_t i = 0; i < board_.size(); ++i) {
        if (board_[i] == 0) {
            emptyPos_ = static_cast<int>(i);
            return;
        }
    }
    throw std::runtime_error("No empty cell found in puzzle");
}

void Puzzle::generateGoalBoard(int size) {
    if (goalSize_ == size && !goalBoard_.empty()) {
        return; // Already generated
    }
    
    goalBoard_.resize(size * size);
    std::fill(goalBoard_.begin(), goalBoard_.end(), 0);
    
    int num = 1;
    int top = 0, bottom = size - 1, left = 0, right = size - 1;
    
    // Generate snail/spiral pattern
    while (top <= bottom && left <= right) {
        // Right
        for (int i = left; i <= right && num < size * size; ++i) {
            goalBoard_[top * size + i] = num++;
        }
        top++;
        
        // Down
        for (int i = top; i <= bottom && num < size * size; ++i) {
            goalBoard_[i * size + right] = num++;
        }
        right--;
        
        // Left
        for (int i = right; i >= left && num < size * size; ++i) {
            goalBoard_[bottom * size + i] = num++;
        }
        bottom--;
        
        // Up
        for (int i = bottom; i >= top && num < size * size; ++i) {
            goalBoard_[i * size + left] = num++;
        }
        left++;
    }
    // Last position is 0 (empty)
    goalSize_ = size;
}

Puzzle Puzzle::generateGoal(int size) {
    generateGoalBoard(size);
    return Puzzle(goalBoard_, size);
}

Puzzle Puzzle::generateRandom(int size) {
    Puzzle puzzle = generateGoal(size);
    
    // Shuffle using random moves to ensure solvability
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Make many random moves
    int numMoves = size * size * size * 10;
    for (int i = 0; i < numMoves; ++i) {
        auto neighbors = puzzle.getNeighbors();
        std::uniform_int_distribution<> dis(0, neighbors.size() - 1);
        puzzle = neighbors[dis(gen)];
    }
    
    return puzzle;
}

int Puzzle::countInversions() const {
    generateGoalBoard(size_);
    
    // Create a mapping from tile value to its goal position
    std::vector<int> goalPos(size_ * size_);
    for (int i = 0; i < size_ * size_; ++i) {
        goalPos[goalBoard_[i]] = i;
    }
    
    // Count inversions based on goal positions
    int inversions = 0;
    for (int i = 0; i < size_ * size_; ++i) {
        if (board_[i] == 0) continue;
        for (int j = i + 1; j < size_ * size_; ++j) {
            if (board_[j] == 0) continue;
            if (goalPos[board_[i]] > goalPos[board_[j]]) {
                inversions++;
            }
        }
    }
    return inversions;
}

int Puzzle::getEmptyRowFromBottom() const {
    generateGoalBoard(size_);
    
    // Find where 0 is in the goal
    int goalEmptyPos = 0;
    for (int i = 0; i < size_ * size_; ++i) {
        if (goalBoard_[i] == 0) {
            goalEmptyPos = i;
            break;
        }
    }
    
    int currentRow = emptyPos_ / size_;
    int goalRow = goalEmptyPos / size_;
    
    return std::abs(currentRow - goalRow);
}

bool Puzzle::isSolvable() const {
    int inversions = countInversions();
    int emptyRowDist = getEmptyRowFromBottom();
    
    if (size_ % 2 == 1) {
        // Odd grid: solvable if inversions is even
        return inversions % 2 == 0;
    } else {
        // Even grid: solvable if (inversions + empty row distance) is even
        return (inversions + emptyRowDist) % 2 == 0;
    }
}

std::vector<Puzzle> Puzzle::getNeighbors() const {
    std::vector<Puzzle> neighbors;
    int row = emptyPos_ / size_;
    int col = emptyPos_ % size_;
    
    // Possible moves: up, down, left, right
    int dRow[] = {-1, 1, 0, 0};
    int dCol[] = {0, 0, -1, 1};
    
    for (int i = 0; i < 4; ++i) {
        int newRow = row + dRow[i];
        int newCol = col + dCol[i];
        
        if (newRow >= 0 && newRow < size_ && newCol >= 0 && newCol < size_) {
            Board newBoard = board_;
            int newPos = newRow * size_ + newCol;
            std::swap(newBoard[emptyPos_], newBoard[newPos]);
            neighbors.emplace_back(newBoard, size_);
        }
    }
    
    return neighbors;
}

bool Puzzle::isGoal() const {
    generateGoalBoard(size_);
    return board_ == goalBoard_;
}

bool Puzzle::operator==(const Puzzle& other) const {
    return size_ == other.size_ && board_ == other.board_;
}

bool Puzzle::operator<(const Puzzle& other) const {
    if (size_ != other.size_) return size_ < other.size_;
    return board_ < other.board_;
}

bool Puzzle::operator>(const Puzzle& other) const {
    return other < *this;
}

size_t Puzzle::hash() const {
    // FNV-1a hash
    size_t h = 14695981039346656037ULL;
    for (uint8_t val : board_) {
        h ^= val;
        h *= 1099511628211ULL;
    }
    return h;
}

std::string Puzzle::toString() const {
    std::ostringstream oss;
    int maxNum = size_ * size_ - 1;
    int width = (maxNum >= 100) ? 3 : (maxNum >= 10) ? 2 : 1;
    
    for (int i = 0; i < size_; ++i) {
        for (int j = 0; j < size_; ++j) {
            if (j > 0) oss << " ";
            int val = board_[i * size_ + j];
            if (val == 0) {
                oss << std::setw(width) << ".";
            } else {
                oss << std::setw(width) << val;
            }
        }
        oss << "\n";
    }
    return oss.str();
}

Puzzle Puzzle::fromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    std::string line;
    int size = 0;
    Board board;
    
    while (std::getline(file, line)) {
        // Remove comments (everything after #)
        size_t commentPos = line.find('#');
        if (commentPos != std::string::npos) {
            line = line.substr(0, commentPos);
        }
        
        // Skip empty lines
        if (line.empty() || line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }
        
        std::istringstream iss(line);
        
        // First non-comment line should be the size
        if (size == 0) {
            if (!(iss >> size) || size < 2) {
                throw std::runtime_error("Invalid puzzle size in file");
            }
            board.reserve(size * size);
            continue;
        }
        
        // Parse board values
        int val;
        while (iss >> val) {
            if (val < 0 || val >= size * size) {
                throw std::runtime_error("Invalid tile value: " + std::to_string(val));
            }
            board.push_back(static_cast<uint8_t>(val));
        }
    }
    
    if (board.size() != static_cast<size_t>(size * size)) {
        throw std::runtime_error("Incomplete puzzle board in file. Expected " + 
                                 std::to_string(size * size) + " tiles, got " + 
                                 std::to_string(board.size()));
    }
    
    // Verify all tiles are present
    std::vector<bool> seen(size * size, false);
    for (uint8_t val : board) {
        if (seen[val]) {
            throw std::runtime_error("Duplicate tile value: " + std::to_string(val));
        }
        seen[val] = true;
    }
    
    return Puzzle(board, size);
}

std::string Puzzle::getMoveDirection(const Puzzle& previous) const {
    int prevEmpty = previous.getEmptyPos();
    int currEmpty = emptyPos_;
    
    int prevRow = prevEmpty / size_;
    int prevCol = prevEmpty % size_;
    int currRow = currEmpty / size_;
    int currCol = currEmpty % size_;
    
    // The tile that moved into the empty space
    int movedTile = board_[prevEmpty];
    
    if (currRow < prevRow) return "Down (tile " + std::to_string(movedTile) + ")";
    if (currRow > prevRow) return "Up (tile " + std::to_string(movedTile) + ")";
    if (currCol < prevCol) return "Right (tile " + std::to_string(movedTile) + ")";
    if (currCol > prevCol) return "Left (tile " + std::to_string(movedTile) + ")";
    
    return "?";
}
