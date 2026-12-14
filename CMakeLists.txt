cmake_minimum_required(VERSION 3.16)

project(sudoku_solver VERSION 1.0.0 LANGUAGES CXX)

add_library(sudoku_core
    src/board.cpp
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
