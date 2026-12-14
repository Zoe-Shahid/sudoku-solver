if(NOT DEFINED PROGRAM OR NOT DEFINED PUZZLE_DIR OR NOT DEFINED INVALID_DIR)
    message(FATAL_ERROR "Missing required test paths.")
endif()

execute_process(
    COMMAND "${PROGRAM}" "${PUZZLE_DIR}/easy.txt"
    RESULT_VARIABLE valid_result
    OUTPUT_VARIABLE valid_output
    ERROR_VARIABLE valid_error
    TIMEOUT 10
)

if(NOT "${valid_result}" STREQUAL "0")
    message(FATAL_ERROR "Valid puzzle returned '${valid_result}': ${valid_error}")
endif()
if(NOT "${valid_output}" MATCHES "Search summary:")
    message(FATAL_ERROR "Valid puzzle output did not include a search summary.")
endif()

foreach(invalid_file IN ITEMS invalid-symbol.txt invalid-row-shape.txt)
    execute_process(
        COMMAND "${PROGRAM}" "${INVALID_DIR}/${invalid_file}"
        RESULT_VARIABLE invalid_result
        OUTPUT_VARIABLE invalid_output
        ERROR_VARIABLE invalid_error
        TIMEOUT 10
    )

    if(NOT "${invalid_result}" STREQUAL "2")
        message(FATAL_ERROR "${invalid_file} returned '${invalid_result}' instead of 2.")
    endif()
    if(NOT "${invalid_error}" MATCHES "Invalid puzzle:")
        message(FATAL_ERROR "${invalid_file} did not report a clear input error.")
    endif()
    if("${invalid_output}" MATCHES "Solution")
        message(FATAL_ERROR "${invalid_file} produced a solution for invalid input.")
    endif()
endforeach()
