#include "sudoku/board.hpp"
#include "sudoku/solver.hpp"

#include <cctype>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>

namespace {

constexpr std::size_t kRequiredCellCount = sudoku::Board::kSize * sudoku::Board::kSize;

std::optional<sudoku::Board> readPuzzle(std::istream& input, std::string& error) {
    sudoku::Board::Grid cells{};
    std::size_t cellCount = 0;
    char character = '\0';

    while (input.get(character)) {
        if (std::isspace(static_cast<unsigned char>(character)) != 0) {
            continue;
        }

        if (character < '0' || character > '9') {
            error = "Puzzle input must contain only digits 0-9 and whitespace.";
            return std::nullopt;
        }

        if (cellCount == kRequiredCellCount) {
            error = "Puzzle input contains more than 81 cell values.";
            return std::nullopt;
        }

        cells[cellCount / sudoku::Board::kSize][cellCount % sudoku::Board::kSize]
            = character - '0';
        ++cellCount;
    }

    if (input.bad()) {
        error = "An error occurred while reading the puzzle file.";
        return std::nullopt;
    }

    if (cellCount != kRequiredCellCount) {
        error = "Puzzle input must contain exactly 81 cell values.";
        return std::nullopt;
    }

    sudoku::Board board{cells};
    if (!board.isValid()) {
        error = "Puzzle contains duplicate values in a row, column, or 3x3 box.";
        return std::nullopt;
    }

    return board;
}

void printUsage(std::ostream& output, const char* executableName) {
    output << "Usage: " << executableName << " <puzzle-file>\n"
           << "Provide a 9x9 grid using digits 1-9 and 0 for empty cells.\n";
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printUsage(std::cerr, argv[0]);
        return 2;
    }

    std::ifstream puzzleFile{argv[1]};
    if (!puzzleFile) {
        std::cerr << "Error: unable to open puzzle file '" << argv[1] << "'.\n";
        return 2;
    }

    std::string parseError;
    std::optional<sudoku::Board> puzzle = readPuzzle(puzzleFile, parseError);
    if (!puzzle.has_value()) {
        std::cerr << "Invalid puzzle: " << parseError << '\n';
        return 2;
    }

    const sudoku::Board originalPuzzle = *puzzle;
    sudoku::SolveStats stats;
    sudoku::Solver solver;

    if (!solver.solve(*puzzle, stats)) {
        std::cout << "No solution exists for this puzzle.\n";
        return 1;
    }

    std::cout << "Puzzle\n";
    originalPuzzle.print(std::cout);
    std::cout << "\nSolution\n";
    puzzle->print(std::cout);
    std::cout << "Search summary: " << stats.recursiveCalls << " recursive calls, "
              << stats.candidateAttempts << " candidate attempts, "
              << stats.backtracks << " backtracks.\n";

    return 0;
}
