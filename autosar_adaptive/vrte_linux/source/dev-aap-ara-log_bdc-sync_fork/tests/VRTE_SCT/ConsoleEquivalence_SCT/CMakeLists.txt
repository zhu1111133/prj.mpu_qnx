#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME ConsoleEquivalence_SCT)

add_executable(${NAME} ${NAME}.cpp)

target_include_directories(${NAME}
    PRIVATE
        ${log-dlt-lib_INCLUDE_DIRS}
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
)

target_link_libraries(${NAME}
    PRIVATE
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_ARA_EXEC}
        ${log-dlt-lib_LIBRARIES}
        rb-aralog-if
)

log_sct(${NAME})

add_test(NAME ${NAME} COMMAND /bin/sh -e -c "\
./${NAME} | cat -v | grep ECU1 | grep -v '\\[Enabled' | grep -v '\\[Init' | \
cut -d' ' -f 13- | sort | uniq -c")

set(FEATURETEST_ENV
    LD_LIBRARY_PATH=${CMAKE_SOURCE_DIR}/_dep_build_Linux_native/usr/lib/x86_64-linux-gnu:${CMAKE_SOURCE_DIR}/_dep_build_Linux_native/usr/lib
    )

set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${FEATURETEST_ENV}")
set_tests_properties(${NAME} PROPERTIES TIMEOUT 2)
set_tests_properties(${NAME} PROPERTIES FAIL_REGULAR_EXPRESSION "\n[ \t]+1")
