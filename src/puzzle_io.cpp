#include "sudoku/puzzle_io.hpp"

#include <cctype>
#include <cstddef>
#include <istream>

namespace sudoku {
namespace {

bool isBlankLine(const std::string& line) noexcept {
    for (const char character : line) {
        if (std::isspace(static_cast<unsigned char>(character)) == 0) {
            return false;
        }
    }

    return true;
}

} // namespace

std::optional<Board> readPuzzle(std::istream& input, std::string& error) {
    Board::Grid cells{};
    std::size_t rowCount = 0;
    std::string line;

    while (std::getline(input, line)) {
        if (isBlankLine(line)) {
            continue;
        }

        if (rowCount == Board::kSize) {
            error = "Puzzle input must contain exactly 9 non-empty rows.";
            return std::nullopt;
        }

        std::size_t columnCount = 0;
        for (const char character : line) {
            if (std::isspace(static_cast<unsigned char>(character)) != 0) {
                continue;
            }

            if (character < '0' || character > '9') {
                error = "Each puzzle cell must be a digit from 0 to 9.";
                return std::nullopt;
            }

            if (columnCount == Board::kSize) {
                error = "Each non-empty puzzle row must contain exactly 9 digits.";
                return std::nullopt;
            }

            cells[rowCount][columnCount] = character - '0';
            ++columnCount;
        }

        if (columnCount != Board::kSize) {
            error = "Each non-empty puzzle row must contain exactly 9 digits.";
            return std::nullopt;
        }

        ++rowCount;
    }

    if (input.bad()) {
        error = "An error occurred while reading the puzzle file.";
        return std::nullopt;
    }

    if (rowCount != Board::kSize) {
        error = "Puzzle input must contain exactly 9 non-empty rows.";
        return std::nullopt;
    }

    Board board{cells};
    if (!board.isValid()) {
        error = "Puzzle contains duplicate values in a row, column, or 3x3 box.";
        return std::nullopt;
    }

    error.clear();
    return board;
}

} // namespace sudoku
