#include "puzzle.hpp"
#include "heuristics.hpp"
#include "solver.hpp"
#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <iomanip>

void printUsage(const char* programName) {
    std::cout << "N-Puzzle Solver - Educational Implementation\n";
    std::cout << "=============================================\n\n";
    std::cout << "Usage: " << programName << " [OPTIONS]\n\n";
    std::cout << "Input Options:\n";
    std::cout << "  -f, --file <file>       Load puzzle from file\n";
    std::cout << "  -r, --random <size>     Generate random puzzle (3, 4, 5, ...)\n\n";
    std::cout << "Algorithm Options:\n";
    std::cout << "  -a, --algorithm <type>  Search algorithm:\n";
    std::cout << "      INFORMED SEARCH (use heuristics):\n";
    std::cout << "        astar     - A* Search [f=g+h] (default, optimal)\n";
    std::cout << "        weighted  - Weighted A* [f=g+w*h] (bounded suboptimal)\n";
    std::cout << "        greedy    - Greedy Best-First [f=h] (fast, not optimal)\n";
    std::cout << "        ida       - IDA* [iterative deepening A*] (memory efficient)\n";
    std::cout << "      UNINFORMED SEARCH (no heuristics):\n";
    std::cout << "        bfs       - Breadth-First Search (optimal, high memory)\n";
    std::cout << "        dfs       - Depth-First Search (not optimal)\n";
    std::cout << "        iddfs     - Iterative Deepening DFS (optimal, low memory)\n";
    std::cout << "        uniform   - Uniform-Cost Search [f=g]\n";
    std::cout << "        bidirectional - Bidirectional BFS\n\n";
    std::cout << "  -h, --heuristic <name>  Heuristic function (for informed search):\n";
    std::cout << "        manhattan - Manhattan distance (default)\n";
    std::cout << "        linear    - Linear conflict (Manhattan + conflicts)\n";
    std::cout << "        misplaced - Misplaced tiles (Hamming distance)\n\n";
    std::cout << "  -w, --weight <value>    Weight for Weighted A* (default: 1.5)\n\n";
    std::cout << "Output Options:\n";
    std::cout << "  -s, --show-states       Show all intermediate states\n";
    std::cout << "  -g, --show-goal         Show goal state for reference\n";
    std::cout << "  -q, --quiet             Only show statistics (no solution)\n\n";
    std::cout << "Comparison Mode:\n";
    std::cout << "  --compare               Compare all algorithms on same puzzle\n";
    std::cout << "  --compare-heuristics    Compare all heuristics with A*\n\n";
    std::cout << "  --help                  Show this help message\n\n";
    std::cout << "Examples:\n";
    std::cout << "  " << programName << " -r 3 -a astar -h manhattan\n";
    std::cout << "  " << programName << " -f puzzle.txt -a ida -h linear\n";
    std::cout << "  " << programName << " -r 3 --compare\n";
    std::cout << "  " << programName << " -r 4 --compare-heuristics\n";
}

void printGoalState(int size) {
    std::cout << "\nGoal state (snail pattern) for " << size << "-puzzle:\n";
    Puzzle goal = Puzzle::generateGoal(size);
    std::cout << goal.toString() << "\n";
}

void printComparisonHeader() {
    std::cout << "\n";
    std::cout << std::left << std::setw(28) << "Algorithm"
              << std::right << std::setw(12) << "Time(s)"
              << std::setw(15) << "Nodes Exp."
              << std::setw(15) << "Max Memory"
              << std::setw(12) << "Solution"
              << std::setw(10) << "Optimal"
              << "\n";
    std::cout << std::string(92, '-') << "\n";
}

void printComparisonRow(const std::string& name, const SearchStats& stats, bool isOptimal) {
    std::cout << std::left << std::setw(28) << name
              << std::right << std::fixed << std::setprecision(6) << std::setw(12) << stats.timeSeconds
              << std::setw(15) << stats.totalOpened
              << std::setw(15) << stats.maxMemory
              << std::setw(12) << (stats.solved ? std::to_string(stats.solutionLength) : "N/A")
              << std::setw(10) << (isOptimal ? "Yes" : "No")
              << "\n";
}

void runComparison(const Puzzle& puzzle, bool compareHeuristics) {
    std::cout << "\n========== ALGORITHM COMPARISON ==========\n";
    std::cout << "Puzzle size: " << puzzle.getSize() << "x" << puzzle.getSize() << "\n";
    std::cout << "Initial state:\n" << puzzle.toString();
    
    if (!puzzle.isSolvable()) {
        std::cout << "\nThis puzzle is UNSOLVABLE!\n";
        return;
    }
    
    int optimalLength = -1;
    
    if (compareHeuristics) {
        // Compare heuristics with A*
        std::cout << "\nComparing heuristics with A* algorithm:\n";
        printComparisonHeader();
        
        std::vector<std::string> heuristics = {"manhattan", "linear", "misplaced"};
        
        for (const auto& h : heuristics) {
            Solver solver(SearchType::ASTAR, h);
            solver.solve(puzzle);
            
            if (optimalLength < 0 && solver.getStats().solved) {
                optimalLength = solver.getStats().solutionLength;
            }
            
            bool isOptimal = solver.getStats().solved && 
                            solver.getStats().solutionLength == optimalLength;
            
            printComparisonRow("A* + " + h, solver.getStats(), isOptimal);
        }
    } else {
        // Compare all algorithms
        std::cout << "\nComparing all algorithms:\n";
        printComparisonHeader();
        
        // First, find optimal solution length with A*
        {
            Solver solver(SearchType::ASTAR, "linear");
            solver.solve(puzzle);
            if (solver.getStats().solved) {
                optimalLength = solver.getStats().solutionLength;
            }
        }
        
        // List of algorithms to compare
        struct AlgConfig {
            SearchType type;
            std::string heuristic;
            std::string displayName;
            bool isOptimal;
        };
        
        std::vector<AlgConfig> algorithms = {
            // Informed search (optimal)
            {SearchType::ASTAR, "manhattan", "A* (Manhattan)", true},
            {SearchType::ASTAR, "linear", "A* (Linear Conflict)", true},
            {SearchType::ASTAR, "misplaced", "A* (Misplaced)", true},
            {SearchType::IDA_STAR, "manhattan", "IDA* (Manhattan)", true},
            {SearchType::IDA_STAR, "linear", "IDA* (Linear Conflict)", true},
            
            // Informed search (not optimal)
            {SearchType::GREEDY, "manhattan", "Greedy (Manhattan)", false},
            {SearchType::GREEDY, "linear", "Greedy (Linear Conflict)", false},
            {SearchType::WEIGHTED_ASTAR, "manhattan", "Weighted A* w=1.5", false},
            
            // Uninformed search
            {SearchType::BFS, "zero", "BFS", true},
            {SearchType::IDDFS, "zero", "IDDFS", true},
            {SearchType::BIDIRECTIONAL, "zero", "Bidirectional", true},
            {SearchType::UNIFORM_COST, "zero", "Uniform-Cost", true},
        };
        
        for (const auto& alg : algorithms) {
            Solver solver(alg.type, alg.heuristic);
            if (alg.type == SearchType::WEIGHTED_ASTAR) {
                solver.setWeight(1.5);
            }
            
            // Skip slow algorithms for larger puzzles
            if (puzzle.getSize() >= 4 && 
                (alg.type == SearchType::BFS || 
                 alg.type == SearchType::IDDFS ||
                 alg.type == SearchType::DFS)) {
                std::cout << std::left << std::setw(28) << alg.displayName
                          << "  (skipped - too slow for " << puzzle.getSize() << "-puzzle)\n";
                continue;
            }
            
            solver.solve(puzzle);
            
            bool actuallyOptimal = solver.getStats().solved && 
                                   solver.getStats().solutionLength == optimalLength;
            
            printComparisonRow(alg.displayName, solver.getStats(), actuallyOptimal);
        }
    }
    
    std::cout << "\nOptimal solution length: " << optimalLength << " moves\n";
    std::cout << "\nLegend:\n";
    std::cout << "  Nodes Exp. = Nodes expanded (time complexity)\n";
    std::cout << "  Max Memory = Maximum states in memory (space complexity)\n";
    std::cout << "  Optimal    = Whether algorithm found shortest solution\n";
}

int main(int argc, char* argv[]) {
    std::string filename;
    int randomSize = 0;
    SearchType searchType = SearchType::ASTAR;
    std::string heuristicName = "manhattan";
    double weight = 1.5;
    bool showStates = false;
    bool showGoal = false;
    bool quiet = false;
    bool compareMode = false;
    bool compareHeuristicsMode = false;
    
    // Parse command line arguments
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        
        if (arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "-f" || arg == "--file") {
            if (i + 1 < argc) {
                filename = argv[++i];
            } else {
                std::cerr << "Error: " << arg << " requires a filename\n";
                return 1;
            }
        } else if (arg == "-r" || arg == "--random") {
            if (i + 1 < argc) {
                randomSize = std::atoi(argv[++i]);
                if (randomSize < 2) {
                    std::cerr << "Error: Random size must be at least 2\n";
                    return 1;
                }
            } else {
                std::cerr << "Error: " << arg << " requires a size\n";
                return 1;
            }
        } else if (arg == "-a" || arg == "--algorithm") {
            if (i + 1 < argc) {
                std::string alg = argv[++i];
                try {
                    searchType = Solver::getSearchType(alg);
                } catch (const std::exception& e) {
                    std::cerr << "Error: " << e.what() << "\n";
                    std::cerr << "Available: astar, weighted, greedy, ida, bfs, dfs, iddfs, uniform, bidirectional\n";
                    return 1;
                }
            } else {
                std::cerr << "Error: " << arg << " requires an algorithm name\n";
                return 1;
            }
        } else if (arg == "-h" || arg == "--heuristic") {
            if (i + 1 < argc) {
                heuristicName = argv[++i];
            } else {
                std::cerr << "Error: " << arg << " requires a heuristic name\n";
                return 1;
            }
        } else if (arg == "-w" || arg == "--weight") {
            if (i + 1 < argc) {
                weight = std::atof(argv[++i]);
                if (weight < 1.0) {
                    std::cerr << "Error: Weight must be >= 1.0\n";
                    return 1;
                }
            } else {
                std::cerr << "Error: " << arg << " requires a weight value\n";
                return 1;
            }
        } else if (arg == "-s" || arg == "--show-states") {
            showStates = true;
        } else if (arg == "-g" || arg == "--show-goal") {
            showGoal = true;
        } else if (arg == "-q" || arg == "--quiet") {
            quiet = true;
        } else if (arg == "--compare") {
            compareMode = true;
        } else if (arg == "--compare-heuristics") {
            compareHeuristicsMode = true;
        } else {
            std::cerr << "Error: Unknown option '" << arg << "'\n";
            printUsage(argv[0]);
            return 1;
        }
    }
    
    // Validate input
    if (filename.empty() && randomSize == 0) {
        std::cerr << "Error: Must specify either -f (file) or -r (random)\n\n";
        printUsage(argv[0]);
        return 1;
    }
    
    if (!filename.empty() && randomSize > 0) {
        std::cerr << "Error: Cannot specify both -f and -r\n";
        return 1;
    }
    
    try {
        // Load or generate puzzle
        Puzzle puzzle(3);
        
        if (!filename.empty()) {
            std::cout << "Loading puzzle from file: " << filename << "\n";
            puzzle = Puzzle::fromFile(filename);
        } else {
            std::cout << "Generating random " << randomSize << "x" << randomSize << " puzzle...\n";
            puzzle = Puzzle::generateRandom(randomSize);
        }
        
        // Run comparison mode if requested
        if (compareMode || compareHeuristicsMode) {
            runComparison(puzzle, compareHeuristicsMode);
            return 0;
        }
        
        std::cout << "\nInitial puzzle state:\n";
        std::cout << puzzle.toString() << "\n";
        
        if (showGoal) {
            printGoalState(puzzle.getSize());
        }
        
        // Check solvability
        if (!puzzle.isSolvable()) {
            std::cout << "==========================================\n";
            std::cout << "This puzzle is UNSOLVABLE!\n";
            std::cout << "==========================================\n";
            std::cout << "\nThe puzzle configuration cannot reach the goal state.\n";
            std::cout << "This is determined by the parity of inversions.\n";
            return 0;
        }
        
        std::cout << "Puzzle is solvable. Starting search...\n";
        std::cout << "Algorithm: " << Solver::getSearchTypeName(searchType) << "\n";
        std::cout << "Heuristic: " << heuristicName << "\n";
        if (searchType == SearchType::WEIGHTED_ASTAR) {
            std::cout << "Weight: " << weight << "\n";
        }
        std::cout << "\n";
        
        // Create solver and solve
        Solver solver(searchType, heuristicName);
        if (searchType == SearchType::WEIGHTED_ASTAR) {
            solver.setWeight(weight);
        }
        
        bool solved = solver.solve(puzzle);
        
        if (solved) {
            solver.printStats();
            if (!quiet) {
                solver.printSolution(showStates);
            }
        } else {
            std::cout << "\n==========================================\n";
            std::cout << "No solution found!\n";
            std::cout << "==========================================\n";
            solver.printStats();
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}
