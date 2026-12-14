#include "sudoku/board.hpp"
#include "sudoku/puzzle_io.hpp"
#include "sudoku/solver.hpp"

#include <fstream>
#include <iostream>
#include <optional>
#include <string>

namespace {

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
    std::optional<sudoku::Board> puzzle = sudoku::readPuzzle(puzzleFile, parseError);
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
