#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME aralog-smoketest)

set(SOURCES
    aralog-smoketest.cpp
)

file(GLOB_RECURSE HEADERS *.h*)

add_executable(${NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${NAME} PRIVATE
                      rb-aralog-if
)
target_include_directories(${NAME}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src/bosch/vrte/log # To access LogManager
)

# Install smoketest
if(INSTALL_IF)
    install(TARGETS ${NAME}
            DESTINATION share/test/smoketest/
            OPTIONAL
    )
endif()

if(REMOTE_TESTS)
    add_test(NAME ${NAME} COMMAND ${REMOTE_RUN}
        --env --libs $<TARGET_FILE_DIR:rb-aralog-core> --args " --smokeTest"
        ${REMOTE_HOST} ${REMOTE_PORT} ${REMOTE_PW} ${NAME})
else()
    add_test(NAME ${NAME} COMMAND ${NAME} --smokeTest)
endif()

set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION
"ECU1 XXXA CTX1 log info V 3 .* TOTAL NO. OF TEST CASES FAILED IN SMOKETEST = 0 "
)
set_tests_properties(${NAME} PROPERTIES TIMEOUT 30)

target_compile_options(${NAME} PRIVATE ${COMPILER_FLAGS})
