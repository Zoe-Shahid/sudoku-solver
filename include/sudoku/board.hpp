#pragma once

#include <array>
#include <cstddef>
#include <iosfwd>

namespace sudoku {

class Board {
public:
    static constexpr std::size_t kSize = 9;
    using Grid = std::array<std::array<int, kSize>, kSize>;

    Board() = default;
    explicit Board(Grid cells);

    int cell(std::size_t row, std::size_t column) const;
    void setCell(std::size_t row, std::size_t column, int value);

    bool isValid() const noexcept;
    bool isComplete() const noexcept;
    void print(std::ostream& output) const;

private:
    Grid cells_{};
};

} // namespace sudoku
