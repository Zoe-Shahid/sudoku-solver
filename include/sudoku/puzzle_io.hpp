#pragma once

#include <iosfwd>
#include <optional>
#include <string>

#include "sudoku/board.hpp"

namespace sudoku {

std::optional<Board> readPuzzle(std::istream& input, std::string& error);

} // namespace sudoku
