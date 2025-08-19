# add_test(
#     NAME
#         build_${VARIANT}
#     COMMAND
#         ${CMAKE_COMMAND}
#         --build ${CMAKE_BINARY_DIR}
#         --config $<CONFIG>
#         --target ${VARIANT}
# )
add_test(
    NAME
        unittest_${VARIANT}_${test_component}
    COMMAND
        ${CMAKE_COMMAND}
            # Mandatory arguments
            -Dexecutable=$<TARGET_FILE:${test_component}>
            -Dtestname=${_testname}
            -DgtestXmlDir=${CMAKE_BINARY_DIR}/../test_output/TEST-${test_component}.xml
            # The testrunner to execute
            -P ${CMAKE_CURRENT_LIST_DIR}/unittestrunner.cmake
    WORKING_DIRECTORY
        ${CMAKE_BINARY_DIR}
)
# set_tests_properties(build_${VARIANT} PROPERTIES FIXTURES_SETUP ${VARIANT}_fixture)
set_tests_properties(unittest_${VARIANT}_${test_component} PROPERTIES FIXTURES_REQUIRED ${VARIANT}_fixture)
