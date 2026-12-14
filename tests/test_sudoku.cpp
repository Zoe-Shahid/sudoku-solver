#include "sudoku/puzzle_io.hpp"
#include "sudoku/solver.hpp"

#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

constexpr char kSolvablePuzzle[] =
    "530070000\n"
    "600195000\n"
    "098000060\n"
    "800060003\n"
    "400803001\n"
    "700020006\n"
    "060000280\n"
    "000419005\n"
    "000080079\n";

constexpr char kSolvedPuzzle[] =
    "534678912\n"
    "672195348\n"
    "198342567\n"
    "859761423\n"
    "426853791\n"
    "713924856\n"
    "961537284\n"
    "287419635\n"
    "345286179\n";

constexpr char kUnsolvablePuzzle[] =
    "134678902\n"
    "672195348\n"
    "098342567\n"
    "859761423\n"
    "426853791\n"
    "713924856\n"
    "961537284\n"
    "287419635\n"
    "345286179\n";

int failures = 0;
int checks = 0;

void check(bool condition, const std::string& description) {
    ++checks;
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << description << '\n';
        return;
    }

    std::cout << "PASS: " << description << '\n';
}

std::optional<sudoku::Board> parse(const std::string& text, std::string& error) {
    std::istringstream input{text};
    return sudoku::readPuzzle(input, error);
}

bool sameBoard(const sudoku::Board& left, const sudoku::Board& right) {
    for (std::size_t row = 0; row < sudoku::Board::kSize; ++row) {
        for (std::size_t column = 0; column < sudoku::Board::kSize; ++column) {
            if (left.cell(row, column) != right.cell(row, column)) {
                return false;
            }
        }
    }

    return true;
}

void testBoardAccessAndValueRange() {
    sudoku::Board board;
    check(board.isValid(), "empty board is valid");
    check(!board.isComplete(), "empty board is not complete");

    board.setCell(0, 0, 7);
    check(board.cell(0, 0) == 7, "Board stores and returns a cell value");

    bool rejectedCellValue = false;
    try {
        board.setCell(0, 0, 10);
    } catch (const std::invalid_argument&) {
        rejectedCellValue = true;
    }
    check(rejectedCellValue, "Board rejects cell values above 9");

    bool rejectedIndex = false;
    try {
        static_cast<void>(board.cell(sudoku::Board::kSize, 0));
    } catch (const std::out_of_range&) {
        rejectedIndex = true;
    }
    check(rejectedIndex, "Board rejects out-of-range coordinates");

    sudoku::Board::Grid invalidCells{};
    invalidCells[0][0] = -1;
    bool rejectedConstructorValue = false;
    try {
        const sudoku::Board invalidBoard{invalidCells};
        static_cast<void>(invalidBoard);
    } catch (const std::invalid_argument&) {
        rejectedConstructorValue = true;
    }
    check(rejectedConstructorValue, "Board constructor rejects negative cell values");
}

void testValidPuzzleSolvesToExpectedBoard() {
    std::string error;
    std::optional<sudoku::Board> puzzle = parse(kSolvablePuzzle, error);
    check(puzzle.has_value(), "valid puzzle input is accepted");
    if (!puzzle.has_value()) {
        return;
    }

    std::optional<sudoku::Board> expected = parse(kSolvedPuzzle, error);
    check(expected.has_value(), "expected solution fixture is valid");
    if (!expected.has_value()) {
        return;
    }

    sudoku::SolveStats stats;
    sudoku::Solver solver;
    check(solver.solve(*puzzle, stats), "valid puzzle is solved");
    check(puzzle->isComplete(), "solver returns a complete valid board");
    check(sameBoard(*puzzle, *expected), "solver returns the expected solution");
}

void testAlreadySolvedPuzzleIsStable() {
    std::string error;
    std::optional<sudoku::Board> puzzle = parse(kSolvedPuzzle, error);
    check(puzzle.has_value(), "already-solved puzzle input is accepted");
    if (!puzzle.has_value()) {
        return;
    }

    const sudoku::Board original = *puzzle;
    sudoku::SolveStats stats;
    sudoku::Solver solver;
    check(solver.solve(*puzzle, stats), "already-solved puzzle succeeds");
    check(sameBoard(*puzzle, original), "already-solved board is unchanged");
}

void testUnsolvablePuzzleIsPreserved() {
    std::string error;
    std::optional<sudoku::Board> puzzle = parse(kUnsolvablePuzzle, error);
    check(puzzle.has_value(), "valid but unsolvable puzzle passes input validation");
    if (!puzzle.has_value()) {
        return;
    }

    const sudoku::Board original = *puzzle;
    sudoku::SolveStats stats;
    sudoku::Solver solver;
    check(!solver.solve(*puzzle, stats), "unsolvable puzzle returns failure");
    check(sameBoard(*puzzle, original), "failed solve restores the original puzzle");
}

void testDuplicateConstraintsAreRejected() {
    std::string error;
    check(!parse(
              "550070000\n600195000\n098000060\n800060003\n400803001\n"
              "700020006\n060000280\n000419005\n000080079\n",
              error),
          "duplicate in a row is rejected");

    check(!parse(
              "530070000\n600195000\n098000060\n500060003\n400803001\n"
              "700020006\n060000280\n000419005\n000080079\n",
              error),
          "duplicate in a column is rejected");

    check(!parse(
              "530070000\n650190000\n098000060\n800060003\n400803001\n"
              "700020006\n060000280\n000419005\n000080079\n",
              error),
          "duplicate in a 3x3 box is rejected");
}

void testMalformedInputIsRejected() {
    std::string error;
    check(!parse(
              "5346789102\n672195348\n198342567\n859761423\n426853791\n"
              "713924856\n961537284\n287419635\n345286179\n",
              error),
          "a cell written as 10 is rejected as an overlong row");

    check(!parse(
              "53467891-\n672195348\n198342567\n859761423\n426853791\n"
              "713924856\n961537284\n287419635\n345286179\n",
              error),
          "negative or non-digit cell input is rejected");

    check(!parse(
              "53467x912\n672195348\n198342567\n859761423\n426853791\n"
              "713924856\n961537284\n287419635\n345286179\n",
              error),
          "non-numeric input is rejected");

    check(!parse(
              "5346789126\n72195348\n198342567\n859761423\n426853791\n"
              "713924856\n961537284\n287419635\n345286179\n",
              error),
          "row-length errors are rejected even when the flattened digit count is 81");

    check(!parse(
              "53467891\n672195348\n198342567\n859761423\n426853791\n"
              "713924856\n961537284\n287419635\n345286179\n",
              error),
          "a row with fewer than 9 digits is rejected");

    check(!parse(
              "534678912\n672195348\n198342567\n859761423\n426853791\n"
              "713924856\n961537284\n287419635\n",
              error),
          "a puzzle with fewer than 9 non-empty rows is rejected");
}

} // namespace

int main() {
    testBoardAccessAndValueRange();
    testValidPuzzleSolvesToExpectedBoard();
    testAlreadySolvedPuzzleIsStable();
    testUnsolvablePuzzleIsPreserved();
    testDuplicateConstraintsAreRejected();
    testMalformedInputIsRejected();

    std::cout << checks - failures << '/' << checks << " checks passed.\n";
    return failures == 0 ? 0 : 1;
}
