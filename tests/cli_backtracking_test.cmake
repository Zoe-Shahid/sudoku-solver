# AI Escargot by Arto Inkala (2006), using the corrected grid definition.
# Puzzle reference: https://www.sudokuwiki.org/Escargot
# Published solution: https://www.suuudokuuu.com/printable/ai-escargot.pdf
if(NOT DEFINED PROGRAM OR NOT DEFINED PUZZLE_FILE OR NOT DEFINED SOLUTION_FILE)
    message(FATAL_ERROR "Missing required backtracking test paths.")
endif()

execute_process(
    COMMAND "${PROGRAM}" "${PUZZLE_FILE}"
    RESULT_VARIABLE solver_result
    OUTPUT_VARIABLE solver_output
    ERROR_VARIABLE solver_error
    TIMEOUT 30
)

if(NOT "${solver_result}" STREQUAL "0")
    message(FATAL_ERROR "AI Escargot returned '${solver_result}': ${solver_error}")
endif()

file(STRINGS "${SOLUTION_FILE}" solution_rows)
list(LENGTH solution_rows solution_row_count)
if(NOT solution_row_count EQUAL 9)
    message(FATAL_ERROR "The expected solution fixture must contain exactly 9 rows.")
endif()

set(expected_solution_block "Solution\n+-------+-------+-------+\n")
set(row_index 0)
foreach(row IN LISTS solution_rows)
    string(SUBSTRING "${row}" 0 1 digit_1)
    string(SUBSTRING "${row}" 1 1 digit_2)
    string(SUBSTRING "${row}" 2 1 digit_3)
    string(SUBSTRING "${row}" 3 1 digit_4)
    string(SUBSTRING "${row}" 4 1 digit_5)
    string(SUBSTRING "${row}" 5 1 digit_6)
    string(SUBSTRING "${row}" 6 1 digit_7)
    string(SUBSTRING "${row}" 7 1 digit_8)
    string(SUBSTRING "${row}" 8 1 digit_9)
    string(APPEND expected_solution_block
        "| ${digit_1} ${digit_2} ${digit_3} | ${digit_4} ${digit_5} ${digit_6} | ${digit_7} ${digit_8} ${digit_9} | \n"
    )
    math(EXPR row_index "${row_index} + 1")
    math(EXPR rows_in_band "${row_index} % 3")
    if(rows_in_band EQUAL 0)
        string(APPEND expected_solution_block "+-------+-------+-------+\n")
    endif()
endforeach()

string(FIND "${solver_output}" "${expected_solution_block}" solution_position)
if(solution_position EQUAL -1)
    message(FATAL_ERROR "Solver output did not match the expected solution block in order.")
endif()

string(
    REGEX MATCH
    "Search summary: ([0-9]+) recursive calls, ([0-9]+) candidate attempts, ([0-9]+) backtracks\\."
    stats_line
    "${solver_output}"
)
if(NOT stats_line)
    message(FATAL_ERROR "Solver output did not contain a parseable search summary.")
endif()

set(candidate_attempts "${CMAKE_MATCH_2}")
set(backtracks "${CMAKE_MATCH_3}")
if(candidate_attempts LESS 1)
    message(FATAL_ERROR "AI Escargot did not produce any candidate attempts.")
endif()
if(backtracks LESS 1)
    message(FATAL_ERROR "AI Escargot did not exercise the backtracking path.")
endif()

message(STATUS "AI Escargot matched the expected solution after ${candidate_attempts} candidate attempts and ${backtracks} backtracks.")
