aux_source_directory(. TEST_SRC_LIST)

include(${PROJ_ROOT}/cmake/Utility.cmake)
foreach (TEST_SRC ${TEST_SRC_LIST})
    STRING(REGEX REPLACE "^\\./|\\.c[a-zA-Z0-9_]*$" "" TEST_EXE_NAME ${TEST_SRC})
    message(STATUS "add test tool:${TEST_EXE_NAME}")
    message(STATUS "code:${TEST_SRC}")


    add_executable(${TEST_EXE_NAME} ${TEST_SRC})

    link_and_include_utility_without_autosar(${TEST_EXE_NAME})
    link_and_include_horizon(${TEST_EXE_NAME})

    if(("${CMAKE_SYSTEM_NAME}" MATCHES "QNX"))
        target_link_libraries(${TEST_EXE_NAME}
            PRIVATE
            c socket
            slog2parse
        )
    else()
            target_link_libraries(${TEST_EXE_NAME}
            PRIVATE
            pthread
        )
    endif()


    install(TARGETS ${TEST_EXE_NAME} ARCHIVE DESTINATION ${INSTALL_PATH_LIB})

endforeach (TEST_SRC ${TEST_SRC_LIST})

