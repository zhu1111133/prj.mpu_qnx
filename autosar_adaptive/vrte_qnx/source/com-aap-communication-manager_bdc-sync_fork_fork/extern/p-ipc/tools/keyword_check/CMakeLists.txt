set(keyword_violation_output ${CMAKE_CURRENT_BINARY_DIR}/keyword_violations.txt)
set(keyword_violation_input ${CMAKE_CURRENT_SOURCE_DIR}/forbidden_keywords.txt)

# Executing keyword checker on the tests directory
add_custom_command(
    OUTPUT ${keyword_violation_output}
    COMMAND python3 ${CMAKE_CURRENT_SOURCE_DIR}/check_keywords.py
        --keywords ${keyword_violation_input}
        --directory tests/
        --output ${keyword_violation_output}
    DEPENDS ${keyword_violation_input}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "Testing keyword violation checker"
    VERBATIM
)

# Checking the result of the keyword checker on the tests directory
set(expected_violation_output ${CMAKE_CURRENT_SOURCE_DIR}/tests/expected_violations.txt)
add_custom_target(test_keyword_checker ALL
    COMMAND cmp ${keyword_violation_output} ${expected_violation_output}
    COMMENT "Comparing keyword violations in tests directory with expected keyword violations"
    DEPENDS ${keyword_violation_output}
    DEPENDS ${expected_violation_output}
)
