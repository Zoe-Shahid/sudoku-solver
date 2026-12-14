cmake_minimum_required(VERSION 3.16)

project(sudoku_solver VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_library(sudoku_core
    src/board.cpp
    src/puzzle_io.cpp
    src/solver.cpp
)

target_include_directories(sudoku_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(sudoku_core PUBLIC cxx_std_17)

add_executable(sudoku-solver src/main.cpp)
target_link_libraries(sudoku-solver PRIVATE sudoku_core)

if(MSVC)
    target_compile_options(sudoku_core PRIVATE /W4 /permissive-)
    target_compile_options(sudoku-solver PRIVATE /W4 /permissive-)
else()
    target_compile_options(sudoku_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(sudoku-solver PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(BUILD_TESTING)
    add_executable(sudoku-tests tests/test_sudoku.cpp)
    target_link_libraries(sudoku-tests PRIVATE sudoku_core)

    if(MSVC)
        target_compile_options(sudoku-tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(sudoku-tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    add_test(NAME sudoku-unit COMMAND sudoku-tests)
    add_test(
        NAME sudoku-cli-input-validation
        COMMAND ${CMAKE_COMMAND}
            "-DPROGRAM=$<TARGET_FILE:sudoku-solver>"
            "-DPUZZLE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/puzzles"
            "-DINVALID_DIR=${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures"
            -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_input_tests.cmake
    )
    add_test(
        NAME sudoku-ai-escargot-backtracking
        COMMAND ${CMAKE_COMMAND}
            "-DPROGRAM=$<TARGET_FILE:sudoku-solver>"
            "-DPUZZLE_FILE=${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/ai-escargot.txt"
            "-DSOLUTION_FILE=${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/ai-escargot-solution.txt"
            -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/cli_backtracking_test.cmake
    )
endif()
