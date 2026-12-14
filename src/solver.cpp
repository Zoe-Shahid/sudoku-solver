#include "sudoku/solver.hpp"

#include <array>

namespace sudoku {
namespace {

struct CellChoice {
    std::size_t row = 0;
    std::size_t column = 0;
    std::array<int, Board::kSize> candidates{};
    std::size_t candidateCount = 0;
};

bool canPlace(const Board& board,
              std::size_t row,
              std::size_t column,
              int value) {
    for (std::size_t index = 0; index < Board::kSize; ++index) {
        if (board.cell(row, index) == value || board.cell(index, column) == value) {
            return false;
        }
    }

    const std::size_t boxStartRow = (row / 3) * 3;
    const std::size_t boxStartColumn = (column / 3) * 3;
    for (std::size_t rowOffset = 0; rowOffset < 3; ++rowOffset) {
        for (std::size_t columnOffset = 0; columnOffset < 3; ++columnOffset) {
            if (board.cell(boxStartRow + rowOffset, boxStartColumn + columnOffset) == value) {
                return false;
            }
        }
    }

    return true;
}

void chooseMostConstrainedCell(const Board& board,
                               CellChoice& choice,
                               bool& foundEmptyCell) {
    foundEmptyCell = false;
    std::size_t smallestCandidateCount = Board::kSize + 1;

    for (std::size_t row = 0; row < Board::kSize; ++row) {
        for (std::size_t column = 0; column < Board::kSize; ++column) {
            if (board.cell(row, column) != 0) {
                continue;
            }

            foundEmptyCell = true;
            CellChoice current;
            current.row = row;
            current.column = column;

            for (int value = 1; value <= 9; ++value) {
                if (canPlace(board, row, column, value)) {
                    current.candidates[current.candidateCount] = value;
                    ++current.candidateCount;
                }
            }

            if (current.candidateCount == 0) {
                choice = current;
                return;
            }

            if (current.candidateCount < smallestCandidateCount) {
                smallestCandidateCount = current.candidateCount;
                choice = current;
            }
        }
    }

}

} // namespace

bool Solver::solve(Board& board, SolveStats& stats) const {
    stats = {};
    if (!board.isValid()) {
        return false;
    }

    return solveRecursive(board, stats);
}

bool Solver::solveRecursive(Board& board, SolveStats& stats) const {
    ++stats.recursiveCalls;

    CellChoice choice;
    bool foundEmptyCell = false;
    chooseMostConstrainedCell(board, choice, foundEmptyCell);

    if (!foundEmptyCell) {
        return true;
    }

    if (choice.candidateCount == 0) {
        return false;
    }

    for (std::size_t index = 0; index < choice.candidateCount; ++index) {
        ++stats.candidateAttempts;
        board.setCell(choice.row, choice.column, choice.candidates[index]);

        if (solveRecursive(board, stats)) {
            return true;
        }

        board.setCell(choice.row, choice.column, 0);
        ++stats.backtracks;
    }

    return false;
}

} // namespace sudoku
