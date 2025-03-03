
pipc_add_test(
    SUFFIX "BT"
    EXECUTABLES
        keyword_check
)

target_sources(${CURRENT_TEST_NAME}_keyword_check PRIVATE keyword_check.cpp)

set(keyword_violation_output ${CMAKE_CURRENT_BINARY_DIR}/keyword_violations.txt)
set(keyword_violation_input ${PROJECT_SOURCE_DIR}/tools/keyword_check/forbidden_keywords.txt)
add_custom_command(
    OUTPUT ${keyword_violation_output}
    COMMAND python3 ${PROJECT_SOURCE_DIR}/tools/keyword_check/check_keywords.py
        --keywords ${keyword_violation_input}
        --directory ${PROJECT_SOURCE_DIR}/src/
        --output ${keyword_violation_output}
    DEPENDS ${keyword_violation_input}
    COMMENT "Checking for keyword violations"
    VERBATIM
)

add_custom_target(keyword_checker ALL
    DEPENDS ${keyword_violation_output}
)

# Install the results file of the keyword check so that it can be
# assessed by BT to pass/fail a test based on whether any forbidden keywords were found.
install(
    FILES ${keyword_violation_output}
    DESTINATION tests/VRTE_BT/keyword_check_BT/etc
)
