# Sudoku Solver

A command-line Sudoku solver written in C++17. It reads a 9×9 puzzle from a text file, validates its structure and starting clues, then searches for a solution with recursive backtracking.

## Features

- Solves standard 9×9 Sudoku puzzles using digits 1–9 and `0` for empty cells.
- Rejects malformed input and starting boards with duplicate clues.
- Chooses an empty cell with the fewest legal values before branching.
- Prints the original puzzle, the solved board, and search counters when a solution is found.
- Includes unit, command-line validation, and AI Escargot backtracking tests.

## Technologies

- C++17
- CMake 3.16 or newer
- CTest, included through CMake's `CTest` module

The project uses only the C++ standard library and CMake; it has no third-party library dependencies.

## How the solver works

Each row, column, and 3×3 box must contain each digit from 1 through 9 at most once. A zero marks an empty cell. A complete board is accepted when it has no empty cells and satisfies those constraints.

The solver uses recursive backtracking. At each step it examines the empty cells, counts the legal candidate digits for each one, and selects the cell with the smallest candidate set. It tries those candidates in ascending order. If a choice leads to a contradiction, the recursive call fails, the solver resets that cell to `0`, and it tries the next candidate. Search counters report recursive calls, candidate attempts, and undone choices (backtracks).

## Puzzle input

Pass a text file containing exactly nine non-empty rows, with exactly nine digits in each row. Use `0` for an empty cell. Whitespace within a row is ignored, and blank lines are skipped. Other characters, incorrect row lengths, a wrong number of non-empty rows, and duplicate clues in a row, column, or box are rejected.

Example input (`puzzles/easy.txt`):

```text
530070000
600195000
098000060
800060003
400803001
700020006
060000280
000419005
000080079
```

The parser validates the input shape and clue conflicts. A structurally valid puzzle can still have no solution; in that case the program reports that no solution exists.

## Build and run

From the repository root, configure and build a Release version:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Run the sample puzzle:

```sh
./build/sudoku-solver puzzles/easy.txt
```

On a Visual Studio generator, the executable is typically under `build/Release/`:

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
.\build\Release\sudoku-solver.exe puzzles\easy.txt
```

The program accepts exactly one puzzle-file path. It exits with status `0` when solved, `1` when a valid puzzle has no solution, and `2` for command-line, file-opening, or puzzle-input errors.

## Example output

For an already solved puzzle containing the following rows as input:

```text
534678912
672195348
198342567
859761423
426853791
713924856
961537284
287419635
345286179
```

the output is:

```text
Puzzle
+-------+-------+-------+
| 5 3 4 | 6 7 8 | 9 1 2 |
| 6 7 2 | 1 9 5 | 3 4 8 |
| 1 9 8 | 3 4 2 | 5 6 7 |
+-------+-------+-------+
| 8 5 9 | 7 6 1 | 4 2 3 |
| 4 2 6 | 8 5 3 | 7 9 1 |
| 7 1 3 | 9 2 4 | 8 5 6 |
+-------+-------+-------+
| 9 6 1 | 5 3 7 | 2 8 4 |
| 2 8 7 | 4 1 9 | 6 3 5 |
| 3 4 5 | 2 8 6 | 1 7 9 |
+-------+-------+-------+

Solution
+-------+-------+-------+
| 5 3 4 | 6 7 8 | 9 1 2 |
| 6 7 2 | 1 9 5 | 3 4 8 |
| 1 9 8 | 3 4 2 | 5 6 7 |
+-------+-------+-------+
| 8 5 9 | 7 6 1 | 4 2 3 |
| 4 2 6 | 8 5 3 | 7 9 1 |
| 7 1 3 | 9 2 4 | 8 5 6 |
+-------+-------+-------+
| 9 6 1 | 5 3 7 | 2 8 4 |
| 2 8 7 | 4 1 9 | 6 3 5 |
| 3 4 5 | 2 8 6 | 1 7 9 |
+-------+-------+-------+
Search summary: 1 recursive calls, 0 candidate attempts, 0 backtracks.
```

The exact search counts depend on the input puzzle. For a puzzle that cannot be solved, the program prints `No solution exists for this puzzle.` and returns status `1`.

## Tests

Build with testing enabled (it is enabled by default when `include(CTest)` sets `BUILD_TESTING`):

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

The suite contains three CTest tests:

- `sudoku-unit` checks board access and value bounds, solving and solved-board behavior, preservation after an unsolvable puzzle, duplicate clues, and malformed input.
- `sudoku-cli-input-validation` invokes the command-line program with a valid sample and invalid fixtures, checking its exit status and error reporting.
- `sudoku-ai-escargot-backtracking` solves the AI Escargot fixture, compares the printed solution with the expected solution fixture, and requires nonzero candidate-attempt and backtrack counts. This verifies that the test puzzle exercises guessing and undoing guesses.

## Project structure

```text
include/sudoku/       Public Board, Solver, and puzzle I/O interfaces
src/                  Board implementation, parser, solver, and CLI entry point
puzzles/              Example puzzle
tests/                Unit tests, CTest scripts, and test fixtures
CMakeLists.txt        Build configuration and CTest registration
```

## Limitations

The program handles standard 9×9 Sudoku only. It uses recursive search with a most-constrained-cell heuristic; it does not provide a graphical interface, puzzle generation, uniqueness checking, or support for other Sudoku sizes. A valid puzzle with multiple solutions is solved by returning the first solution found.

## Acknowledgment

The AI Escargot puzzle and its expected solution are included as a backtracking test fixture, with source references documented in `tests/cli_backtracking_test.cmake`.
---

## Copyright

© 2026 Zoe-Shahid. All rights reserved.

This project and its original source code are protected by copyright. No permission is granted to copy, modify, distribute, or reuse this work without prior written permission from the copyright holder.

Third-party materials, if any, remain subject to their respective owners' rights.
