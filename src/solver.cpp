#include "solver.hpp"
#include <queue>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include <chrono>
#include <iostream>
#include <iomanip>
#include <stack>
#include <limits>

Solver::Solver(SearchType type, const std::string& heuristicName)
    : searchType_(type), heuristicName_(heuristicName), weight_(1.0), depthLimit_(1000) {
    heuristic_ = Heuristics::getHeuristic(heuristicName);
    stats_ = {0, 0, 0, 0, false, 0.0, "", ""};
}

void Solver::setHeuristic(const std::string& name) {
    heuristicName_ = name;
    heuristic_ = Heuristics::getHeuristic(name);
}

int Solver::calculateF(int g, int h) const {
    switch (searchType_) {
        case SearchType::ASTAR:
            return g + h;
        case SearchType::WEIGHTED_ASTAR:
            return g + static_cast<int>(weight_ * h);
        case SearchType::UNIFORM_COST:
        case SearchType::BFS:
            return g;
        case SearchType::GREEDY:
            return h;
        default:
            return g + h;
    }
}

void Solver::reconstructPath(std::shared_ptr<SearchNode> node) {
    solution_.clear();
    while (node) {
        solution_.push_back(node->state);
        node = node->parent;
    }
    std::reverse(solution_.begin(), solution_.end());
}

bool Solver::solve(const Puzzle& initial) {
    auto startTime = std::chrono::high_resolution_clock::now();
    
    // Reset stats
    stats_ = {0, 0, 0, 0, false, 0.0, getSearchTypeName(searchType_), heuristicName_};
    solution_.clear();
    
    // Initialize heuristics with puzzle size
    Heuristics::initialize(initial.getSize());
    
    // Check if puzzle is solvable
    if (!initial.isSolvable()) {
        auto endTime = std::chrono::high_resolution_clock::now();
        stats_.timeSeconds = std::chrono::duration<double>(endTime - startTime).count();
        return false;
    }
    
    // Check if already solved
    if (initial.isGoal()) {
        solution_.push_back(initial);
        stats_.solved = true;
        stats_.solutionLength = 0;
        stats_.totalOpened = 1;
        stats_.maxMemory = 1;
        auto endTime = std::chrono::high_resolution_clock::now();
        stats_.timeSeconds = std::chrono::duration<double>(endTime - startTime).count();
        return true;
    }
    
    bool result = false;
    
    // Dispatch to appropriate algorithm
    switch (searchType_) {
        case SearchType::ASTAR:
        case SearchType::WEIGHTED_ASTAR:
        case SearchType::GREEDY:
        case SearchType::UNIFORM_COST:
            result = solveAStar(initial);
            break;
        case SearchType::IDA_STAR:
            result = solveIDA(initial);
            break;
        case SearchType::BFS:
            result = solveBFS(initial);
            break;
        case SearchType::DFS:
            result = solveDFS(initial);
            break;
        case SearchType::IDDFS:
            result = solveIDDFS(initial);
            break;
        case SearchType::BIDIRECTIONAL:
            result = solveBidirectional(initial);
            break;
        default:
            result = solveAStar(initial);
    }
    
    auto endTime = std::chrono::high_resolution_clock::now();
    stats_.timeSeconds = std::chrono::duration<double>(endTime - startTime).count();
    
    return result;
}

// ==================== A* / Weighted A* / Greedy / Uniform-Cost ====================
bool Solver::solveAStar(const Puzzle& initial) {
    auto cmp = [](const std::shared_ptr<SearchNode>& a, const std::shared_ptr<SearchNode>& b) {
        return *a > *b;
    };
    std::priority_queue<std::shared_ptr<SearchNode>, 
                        std::vector<std::shared_ptr<SearchNode>>,
                        decltype(cmp)> openQueue(cmp);
    
    std::unordered_set<Puzzle, PuzzleHash> closedSet;
    std::unordered_map<Puzzle, int, PuzzleHash> openSet;
    
    int h0 = (searchType_ == SearchType::UNIFORM_COST) ? 0 : heuristic_(initial);
    auto startNode = std::make_shared<SearchNode>(initial, 0, h0);
    startNode->f = calculateF(0, h0);
    
    openQueue.push(startNode);
    openSet[initial] = 0;
    stats_.nodesGenerated = 1;
    
    size_t maxMemory = 1;
    
    while (!openQueue.empty()) {
        auto current = openQueue.top();
        openQueue.pop();
        
        stats_.totalOpened++;
        
        auto it = openSet.find(current->state);
        if (it == openSet.end()) continue;
        if (current->g > it->second) continue;
        
        openSet.erase(current->state);
        closedSet.insert(current->state);
        
        if (current->state.isGoal()) {
            reconstructPath(current);
            stats_.solved = true;
            stats_.solutionLength = static_cast<int>(solution_.size()) - 1;
            stats_.maxMemory = maxMemory;
            return true;
        }
        
        for (const auto& neighborState : current->state.getNeighbors()) {
            if (closedSet.count(neighborState)) continue;
            
            int newG = current->g + 1;
            
            auto openIt = openSet.find(neighborState);
            if (openIt != openSet.end() && openIt->second <= newG) continue;
            
            int h = (searchType_ == SearchType::UNIFORM_COST) ? 0 : heuristic_(neighborState);
            auto newNode = std::make_shared<SearchNode>(neighborState, newG, h, current);
            newNode->f = calculateF(newG, h);
            
            openQueue.push(newNode);
            openSet[neighborState] = newG;
            stats_.nodesGenerated++;
            
            size_t currentMemory = openQueue.size() + closedSet.size();
            maxMemory = std::max(maxMemory, currentMemory);
        }
    }
    
    stats_.maxMemory = maxMemory;
    return false;
}

// ==================== IDA* (Iterative Deepening A*) ====================
bool Solver::solveIDA(const Puzzle& initial) {
    int threshold = heuristic_(initial);
    std::vector<Puzzle> path;
    path.push_back(initial);
    
    stats_.maxMemory = 1;
    
    while (true) {
        size_t nodesExpanded = 0;
        int result = idaSearch(initial, 0, threshold, path, nodesExpanded);
        stats_.totalOpened += nodesExpanded;
        
        if (result == -1) { // Found
            solution_ = path;
            stats_.solved = true;
            stats_.solutionLength = static_cast<int>(solution_.size()) - 1;
            return true;
        }
        
        if (result == std::numeric_limits<int>::max()) {
            return false; // No solution
        }
        
        threshold = result; // Next threshold
    }
}

int Solver::idaSearch(const Puzzle& current, int g, int threshold,
                      std::vector<Puzzle>& path, size_t& nodesExpanded) {
    int f = g + heuristic_(current);
    
    if (f > threshold) return f;
    
    if (current.isGoal()) return -1; // Found
    
    nodesExpanded++;
    stats_.nodesGenerated++;
    stats_.maxMemory = std::max(stats_.maxMemory, path.size());
    
    int minThreshold = std::numeric_limits<int>::max();
    
    for (const auto& neighbor : current.getNeighbors()) {
        // Avoid going back to parent
        if (path.size() >= 2 && neighbor == path[path.size() - 2]) continue;
        
        path.push_back(neighbor);
        int result = idaSearch(neighbor, g + 1, threshold, path, nodesExpanded);
        
        if (result == -1) return -1; // Found
        if (result < minThreshold) minThreshold = result;
        
        path.pop_back();
    }
    
    return minThreshold;
}

// ==================== BFS (Breadth-First Search) ====================
bool Solver::solveBFS(const Puzzle& initial) {
    std::queue<std::shared_ptr<SearchNode>> queue;
    std::unordered_set<Puzzle, PuzzleHash> visited;
    
    auto startNode = std::make_shared<SearchNode>(initial, 0, 0);
    queue.push(startNode);
    visited.insert(initial);
    stats_.nodesGenerated = 1;
    
    size_t maxMemory = 1;
    
    while (!queue.empty()) {
        auto current = queue.front();
        queue.pop();
        
        stats_.totalOpened++;
        
        if (current->state.isGoal()) {
            reconstructPath(current);
            stats_.solved = true;
            stats_.solutionLength = static_cast<int>(solution_.size()) - 1;
            stats_.maxMemory = maxMemory;
            return true;
        }
        
        for (const auto& neighborState : current->state.getNeighbors()) {
            if (visited.count(neighborState)) continue;
            
            visited.insert(neighborState);
            auto newNode = std::make_shared<SearchNode>(neighborState, current->g + 1, 0, current);
            queue.push(newNode);
            stats_.nodesGenerated++;
            
            size_t currentMemory = queue.size() + visited.size();
            maxMemory = std::max(maxMemory, currentMemory);
        }
    }
    
    stats_.maxMemory = maxMemory;
    return false;
}

// ==================== DFS (Depth-First Search with limit) ====================
bool Solver::solveDFS(const Puzzle& initial) {
    std::vector<Puzzle> path;
    std::unordered_set<Puzzle, PuzzleHash> visited;
    
    path.push_back(initial);
    visited.insert(initial);
    stats_.nodesGenerated = 1;
    
    if (dfsRecursive(initial, 0, path, visited)) {
        solution_ = path;
        stats_.solved = true;
        stats_.solutionLength = static_cast<int>(solution_.size()) - 1;
        return true;
    }
    
    return false;
}

bool Solver::dfsRecursive(const Puzzle& current, int depth,
                          std::vector<Puzzle>& path,
                          std::unordered_set<Puzzle, PuzzleHash>& visited) {
    stats_.totalOpened++;
    stats_.maxMemory = std::max(stats_.maxMemory, path.size());
    
    if (current.isGoal()) return true;
    if (depth >= depthLimit_) return false;
    
    for (const auto& neighbor : current.getNeighbors()) {
        if (visited.count(neighbor)) continue;
        
        visited.insert(neighbor);
        path.push_back(neighbor);
        stats_.nodesGenerated++;
        
        if (dfsRecursive(neighbor, depth + 1, path, visited)) {
            return true;
        }
        
        path.pop_back();
        visited.erase(neighbor);
    }
    
    return false;
}

// ==================== IDDFS (Iterative Deepening DFS) ====================
bool Solver::solveIDDFS(const Puzzle& initial) {
    for (int maxDepth = 0; maxDepth < 200; ++maxDepth) {
        std::vector<Puzzle> path;
        path.push_back(initial);
        
        if (iddfsHelper(initial, 0, maxDepth, path)) {
            solution_ = path;
            stats_.solved = true;
            stats_.solutionLength = static_cast<int>(solution_.size()) - 1;
            return true;
        }
    }
    
    return false;
}

bool Solver::iddfsHelper(const Puzzle& current, int depth, int maxDepth,
                         std::vector<Puzzle>& path) {
    stats_.totalOpened++;
    stats_.nodesGenerated++;
    stats_.maxMemory = std::max(stats_.maxMemory, path.size());
    
    if (current.isGoal()) return true;
    if (depth >= maxDepth) return false;
    
    for (const auto& neighbor : current.getNeighbors()) {
        // Avoid going back to parent (simple cycle detection)
        if (path.size() >= 2 && neighbor == path[path.size() - 2]) continue;
        
        path.push_back(neighbor);
        
        if (iddfsHelper(neighbor, depth + 1, maxDepth, path)) {
            return true;
        }
        
        path.pop_back();
    }
    
    return false;
}

// ==================== Bidirectional Search ====================
bool Solver::solveBidirectional(const Puzzle& initial) {
    Puzzle goal = Puzzle::generateGoal(initial.getSize());
    
    // Forward and backward frontiers
    std::unordered_map<Puzzle, std::shared_ptr<SearchNode>, PuzzleHash> forwardVisited;
    std::unordered_map<Puzzle, std::shared_ptr<SearchNode>, PuzzleHash> backwardVisited;
    
    std::queue<std::shared_ptr<SearchNode>> forwardQueue;
    std::queue<std::shared_ptr<SearchNode>> backwardQueue;
    
    auto forwardStart = std::make_shared<SearchNode>(initial, 0, 0);
    auto backwardStart = std::make_shared<SearchNode>(goal, 0, 0);
    
    forwardQueue.push(forwardStart);
    backwardQueue.push(backwardStart);
    forwardVisited[initial] = forwardStart;
    backwardVisited[goal] = backwardStart;
    
    stats_.nodesGenerated = 2;
    size_t maxMemory = 2;
    
    while (!forwardQueue.empty() && !backwardQueue.empty()) {
        // Expand forward
        if (!forwardQueue.empty()) {
            auto current = forwardQueue.front();
            forwardQueue.pop();
            stats_.totalOpened++;
            
            // Check if we've met the backward search
            auto it = backwardVisited.find(current->state);
            if (it != backwardVisited.end()) {
                // Reconstruct path
                std::vector<Puzzle> forwardPath;
                auto node = current;
                while (node) {
                    forwardPath.push_back(node->state);
                    node = node->parent;
                }
                std::reverse(forwardPath.begin(), forwardPath.end());
                
                // Backward path (skip first node as it's the meeting point)
                node = it->second->parent;
                while (node) {
                    forwardPath.push_back(node->state);
                    node = node->parent;
                }
                
                solution_ = forwardPath;
                stats_.solved = true;
                stats_.solutionLength = static_cast<int>(solution_.size()) - 1;
                stats_.maxMemory = maxMemory;
                return true;
            }
            
            for (const auto& neighbor : current->state.getNeighbors()) {
                if (forwardVisited.count(neighbor)) continue;
                
                auto newNode = std::make_shared<SearchNode>(neighbor, current->g + 1, 0, current);
                forwardQueue.push(newNode);
                forwardVisited[neighbor] = newNode;
                stats_.nodesGenerated++;
            }
        }
        
        // Expand backward
        if (!backwardQueue.empty()) {
            auto current = backwardQueue.front();
            backwardQueue.pop();
            stats_.totalOpened++;
            
            // Check if we've met the forward search
            auto it = forwardVisited.find(current->state);
            if (it != forwardVisited.end()) {
                // Reconstruct path
                std::vector<Puzzle> forwardPath;
                auto node = it->second;
                while (node) {
                    forwardPath.push_back(node->state);
                    node = node->parent;
                }
                std::reverse(forwardPath.begin(), forwardPath.end());
                
                // Backward path (skip first node as it's the meeting point)
                node = current->parent;
                while (node) {
                    forwardPath.push_back(node->state);
                    node = node->parent;
                }
                
                solution_ = forwardPath;
                stats_.solved = true;
                stats_.solutionLength = static_cast<int>(solution_.size()) - 1;
                stats_.maxMemory = maxMemory;
                return true;
            }
            
            for (const auto& neighbor : current->state.getNeighbors()) {
                if (backwardVisited.count(neighbor)) continue;
                
                auto newNode = std::make_shared<SearchNode>(neighbor, current->g + 1, 0, current);
                backwardQueue.push(newNode);
                backwardVisited[neighbor] = newNode;
                stats_.nodesGenerated++;
            }
        }
        
        size_t currentMemory = forwardVisited.size() + backwardVisited.size();
        maxMemory = std::max(maxMemory, currentMemory);
    }
    
    stats_.maxMemory = maxMemory;
    return false;
}

void Solver::printSolution(bool showStates) const {
    if (!stats_.solved) {
        std::cout << "No solution found.\n";
        return;
    }
    
    std::cout << "\n========== SOLUTION ==========\n";
    std::cout << "Number of moves: " << stats_.solutionLength << "\n\n";
    
    if (showStates) {
        for (size_t i = 0; i < solution_.size(); ++i) {
            if (i == 0) {
                std::cout << "Initial state:\n";
            } else {
                std::string move = solution_[i].getMoveDirection(solution_[i-1]);
                std::cout << "Move " << i << ": " << move << "\n";
            }
            std::cout << solution_[i].toString() << "\n";
        }
    } else {
        std::cout << "Initial state:\n";
        std::cout << solution_.front().toString() << "\n";
        
        std::cout << "Moves: ";
        for (size_t i = 1; i < solution_.size(); ++i) {
            std::string move = solution_[i].getMoveDirection(solution_[i-1]);
            if (i > 1) std::cout << " -> ";
            std::cout << move;
        }
        std::cout << "\n\n";
        
        std::cout << "Final state:\n";
        std::cout << solution_.back().toString() << "\n";
    }
}

void Solver::printStats() const {
    std::cout << "\n========== STATISTICS ==========\n";
    std::cout << "Algorithm: " << getSearchTypeName(searchType_) << "\n";
    std::cout << "Heuristic: " << heuristicName_;
    if (searchType_ == SearchType::WEIGHTED_ASTAR) {
        std::cout << " (weight=" << weight_ << ")";
    }
    std::cout << "\n";
    std::cout << "Solved: " << (stats_.solved ? "Yes" : "No") << "\n";
    std::cout << "Time: " << std::fixed << std::setprecision(6) << stats_.timeSeconds << " seconds\n";
    std::cout << "Nodes expanded (time complexity): " << stats_.totalOpened << "\n";
    std::cout << "Nodes generated: " << stats_.nodesGenerated << "\n";
    std::cout << "Max memory (space complexity): " << stats_.maxMemory << " states\n";
    if (stats_.solved) {
        std::cout << "Solution length: " << stats_.solutionLength << " moves\n";
    }
    std::cout << "=================================\n";
}

std::string Solver::getSearchTypeName(SearchType type) {
    switch (type) {
        case SearchType::ASTAR:
            return "A* Search";
        case SearchType::WEIGHTED_ASTAR:
            return "Weighted A* Search";
        case SearchType::UNIFORM_COST:
            return "Uniform-Cost Search";
        case SearchType::GREEDY:
            return "Greedy Best-First Search";
        case SearchType::IDA_STAR:
            return "IDA* (Iterative Deepening A*)";
        case SearchType::BFS:
            return "Breadth-First Search (BFS)";
        case SearchType::DFS:
            return "Depth-First Search (DFS)";
        case SearchType::IDDFS:
            return "Iterative Deepening DFS (IDDFS)";
        case SearchType::BIDIRECTIONAL:
            return "Bidirectional Search";
        default:
            return "Unknown";
    }
}

SearchType Solver::getSearchType(const std::string& name) {
    if (name == "astar" || name == "a*" || name == "a") {
        return SearchType::ASTAR;
    } else if (name == "weighted" || name == "wa*" || name == "wastar") {
        return SearchType::WEIGHTED_ASTAR;
    } else if (name == "uniform" || name == "ucs") {
        return SearchType::UNIFORM_COST;
    } else if (name == "greedy") {
        return SearchType::GREEDY;
    } else if (name == "ida" || name == "ida*" || name == "idastar") {
        return SearchType::IDA_STAR;
    } else if (name == "bfs") {
        return SearchType::BFS;
    } else if (name == "dfs") {
        return SearchType::DFS;
    } else if (name == "iddfs" || name == "id") {
        return SearchType::IDDFS;
    } else if (name == "bidirectional" || name == "bidi" || name == "bi") {
        return SearchType::BIDIRECTIONAL;
    }
    throw std::runtime_error("Unknown algorithm: " + name);
}

std::vector<std::string> Solver::getAvailableAlgorithms() {
    return {
        "astar",       // A* Search
        "weighted",    // Weighted A*
        "greedy",      // Greedy Best-First
        "ida",         // IDA*
        "bfs",         // Breadth-First Search
        "dfs",         // Depth-First Search
        "iddfs",       // Iterative Deepening DFS
        "uniform",     // Uniform-Cost Search
        "bidirectional" // Bidirectional Search
    };
}
