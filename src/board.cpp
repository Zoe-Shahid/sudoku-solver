#include "sudoku/board.hpp"

#include <array>
#include <ostream>
#include <stdexcept>

namespace sudoku {
namespace {

bool unitHasNoDuplicates(const Board::Grid& cells,
                         std::size_t fixedIndex,
                         bool inspectRow) noexcept {
    std::array<bool, Board::kSize + 1> seen{};

    for (std::size_t offset = 0; offset < Board::kSize; ++offset) {
        const int value = inspectRow
            ? cells[fixedIndex][offset]
            : cells[offset][fixedIndex];

        if (value == 0) {
            continue;
        }

        if (seen[static_cast<std::size_t>(value)]) {
            return false;
        }
        seen[static_cast<std::size_t>(value)] = true;
    }

    return true;
}

bool boxHasNoDuplicates(const Board::Grid& cells,
                        std::size_t startRow,
                        std::size_t startColumn) noexcept {
    std::array<bool, Board::kSize + 1> seen{};

    for (std::size_t rowOffset = 0; rowOffset < 3; ++rowOffset) {
        for (std::size_t columnOffset = 0; columnOffset < 3; ++columnOffset) {
            const int value = cells[startRow + rowOffset][startColumn + columnOffset];

            if (value == 0) {
                continue;
            }

            if (seen[static_cast<std::size_t>(value)]) {
                return false;
            }
            seen[static_cast<std::size_t>(value)] = true;
        }
    }

    return true;
}

} // namespace

Board::Board(Grid cells)
    : cells_(cells) {
    for (const auto& row : cells_) {
        for (const int value : row) {
            if (value < 0 || value > 9) {
                throw std::invalid_argument("Sudoku cell values must be between 0 and 9.");
            }
        }
    }
}

int Board::cell(std::size_t row, std::size_t column) const {
    return cells_.at(row).at(column);
}

void Board::setCell(std::size_t row, std::size_t column, int value) {
    if (value < 0 || value > 9) {
        throw std::invalid_argument("Sudoku cell values must be between 0 and 9.");
    }

    cells_.at(row).at(column) = value;
}

bool Board::isValid() const noexcept {
    for (std::size_t index = 0; index < kSize; ++index) {
        if (!unitHasNoDuplicates(cells_, index, true)
            || !unitHasNoDuplicates(cells_, index, false)) {
            return false;
        }
    }

    for (std::size_t row = 0; row < kSize; row += 3) {
        for (std::size_t column = 0; column < kSize; column += 3) {
            if (!boxHasNoDuplicates(cells_, row, column)) {
                return false;
            }
        }
    }

    return true;
}

bool Board::isComplete() const noexcept {
    if (!isValid()) {
        return false;
    }

    for (const auto& row : cells_) {
        for (const int value : row) {
            if (value == 0) {
                return false;
            }
        }
    }

    return true;
}

void Board::print(std::ostream& output) const {
    constexpr char kHorizontalBorder[] = "+-------+-------+-------+\n";

    output << kHorizontalBorder;
    for (std::size_t row = 0; row < kSize; ++row) {
        output << "| ";
        for (std::size_t column = 0; column < kSize; ++column) {
            const int value = cells_[row][column];
            output << (value == 0 ? '.' : static_cast<char>('0' + value)) << ' ';

            if ((column + 1) % 3 == 0) {
                output << "| ";
            }
        }
        output << '\n';

        if ((row + 1) % 3 == 0) {
            output << kHorizontalBorder;
        }
    }
}

} // namespace sudoku
