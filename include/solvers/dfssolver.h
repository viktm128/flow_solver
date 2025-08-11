//
// Created by vikra on 8/10/2025.
//

#ifndef DFSSOLVER_H
#define DFSSOLVER_H

#include "solver.h"

class DFSSolver : public Solver {
public:
    // Constructor passes OutputConfig up to Solver
    explicit DFSSolver();

    // Name for identification (optional override)
    std::string name() const override { return "DFS"; }

    // Core solving function (DFS implementation will go in .cpp)
    bool solve(Board& board) override;

private:
    // Any DFS-specific helper functions
    bool dfs_step(Board& board, int depth);

    // DFS-specific member variables (if needed)
    int max_depth_ = 0; // example placeholder
};

#endif //DFSSOLVER_H
