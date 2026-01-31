#ifndef SOLVER_HPP
#define SOLVER_HPP

#include "puzzle.hpp"
#include "heuristics.hpp"
#include <vector>
#include <string>
#include <memory>
#include <functional>

// Search algorithm types
enum class SearchType {
    // Informed Search Algorithms
    ASTAR,          // A* search: f(n) = g(n) + h(n) - Optimal, complete
    WEIGHTED_ASTAR, // Weighted A*: f(n) = g(n) + w*h(n) - Bounded suboptimal
    GREEDY,         // Greedy best-first: f(n) = h(n) - Fast but not optimal
    IDA_STAR,       // Iterative Deepening A* - Memory efficient, optimal
    
    // Uninformed Search Algorithms
    BFS,            // Breadth-First Search - Optimal but memory intensive
    DFS,            // Depth-First Search - Memory efficient but not optimal
    IDDFS,          // Iterative Deepening DFS - Optimal, memory efficient
    UNIFORM_COST,   // Uniform-cost: f(n) = g(n), h(n) = 0
    BIDIRECTIONAL   // Bidirectional BFS - Meets in the middle
};

// Statistics from the search
struct SearchStats {
    size_t totalOpened;      // Total states selected from opened set (time complexity)
    size_t maxMemory;        // Maximum states in memory at once (space complexity)
    size_t nodesGenerated;   // Total nodes generated
    int solutionLength;      // Number of moves in solution
    bool solved;             // Whether a solution was found
    double timeSeconds;      // Time taken to solve
    std::string algorithm;   // Algorithm used
    std::string heuristic;   // Heuristic used
};

// Node in the search tree
struct SearchNode {
    Puzzle state;
    int g;                   // Cost from start
    int h;                   // Heuristic estimate to goal
    int f;                   // Total: g + h (for A*), g (uniform), h (greedy)
    std::shared_ptr<SearchNode> parent;
    
    SearchNode(const Puzzle& p, int gVal, int hVal, std::shared_ptr<SearchNode> par = nullptr)
        : state(p), g(gVal), h(hVal), f(gVal + hVal), parent(par) {}
    
    // For priority queue (min-heap based on f value)
    bool operator>(const SearchNode& other) const {
        if (f != other.f) return f > other.f;
        // Tie-breaking: prefer lower h (closer to goal)
        return h > other.h;
    }
};

class Solver {
public:
    Solver(SearchType type = SearchType::ASTAR, const std::string& heuristicName = "manhattan");
    
    // Solve the puzzle, returns true if solvable
    bool solve(const Puzzle& initial);
    
    // Get the solution path (sequence of states)
    const std::vector<Puzzle>& getSolution() const { return solution_; }
    
    // Get search statistics
    const SearchStats& getStats() const { return stats_; }
    
    // Set search type
    void setSearchType(SearchType type) { searchType_ = type; }
    
    // Set heuristic
    void setHeuristic(const std::string& name);
    
    // Set weight for Weighted A*
    void setWeight(double w) { weight_ = w; }
    
    // Set depth limit for DFS
    void setDepthLimit(int limit) { depthLimit_ = limit; }
    
    // Print solution
    void printSolution(bool showStates = true) const;
    
    // Print statistics
    void printStats() const;
    
    // Get search type name
    static std::string getSearchTypeName(SearchType type);
    
    // Get search type from string
    static SearchType getSearchType(const std::string& name);
    
    // Get all available algorithms
    static std::vector<std::string> getAvailableAlgorithms();
    
private:
    SearchType searchType_;
    HeuristicFunc heuristic_;
    std::string heuristicName_;
    std::vector<Puzzle> solution_;
    SearchStats stats_;
    double weight_ = 1.0;      // For Weighted A*
    int depthLimit_ = 1000;    // For DFS
    
    // Algorithm implementations
    bool solveAStar(const Puzzle& initial);
    bool solveIDA(const Puzzle& initial);
    bool solveBFS(const Puzzle& initial);
    bool solveDFS(const Puzzle& initial);
    bool solveIDDFS(const Puzzle& initial);
    bool solveBidirectional(const Puzzle& initial);
    
    // IDA* helper
    int idaSearch(const Puzzle& current, int g, int threshold, 
                  std::vector<Puzzle>& path, size_t& nodesExpanded);
    
    // DFS helper
    bool dfsRecursive(const Puzzle& current, int depth, 
                      std::vector<Puzzle>& path,
                      std::unordered_set<Puzzle, PuzzleHash>& visited);
    
    // IDDFS helper
    bool iddfsHelper(const Puzzle& current, int depth, int maxDepth,
                     std::vector<Puzzle>& path);
    
    // Calculate f value based on search type
    int calculateF(int g, int h) const;
    
    // Reconstruct path from goal node
    void reconstructPath(std::shared_ptr<SearchNode> node);
};
};

#endif // SOLVER_HPP
