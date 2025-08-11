//
// Created by vikra on 8/10/2025.
//

#ifndef SOLVER_H
#define SOLVER_H

#include "board.h"
#include <string>

class Solver {
public:
    explicit Solver();
    virtual ~Solver() = default;

    // Core contract
    virtual bool solve(Board& board) = 0;
    virtual std::string name() const { return "base"; }

protected:
    // Shared helpers (impl in solver.cpp)
    void log_step(const Board& board, int step) const;
    void write_final(const Board& board) const;
};
#endif //SOLVER_H
