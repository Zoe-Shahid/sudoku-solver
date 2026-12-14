#pragma once

#include <cstddef>

#include "sudoku/board.hpp"

namespace sudoku {

struct SolveStats {
    std::size_t recursiveCalls = 0;
    std::size_t candidateAttempts = 0;
    std::size_t backtracks = 0;
};

class Solver {
public:
    bool solve(Board& board, SolveStats& stats) const;

private:
    bool solveRecursive(Board& board, SolveStats& stats) const;
};

} // namespace sudoku
