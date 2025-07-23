#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2020-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME featureTest)

# version.h is only needed for featuretest, hence generating it under tests directory
configure_file(${CMAKE_SOURCE_DIR}/cmake/version.h.in ${CMAKE_SOURCE_DIR}/tests/include/version.h)

file(GLOB_RECURSE HEADERS *.h*)
add_executable(${NAME} featuretest.cpp ${HEADERS})

target_include_directories(${NAME}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/tests/include/
        ${log-dlt-lib_INCLUDE_DIRS}
)

target_link_libraries(${NAME}
    PRIVATE
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_ARA_EXEC}
        ${log-dlt-lib_LIBRARIES}
        log::Testing
        rb-aralog-if
)

target_compile_options(${NAME} PRIVATE ${COMPILER_FLAGS})

# Install feature test
if(INSTALL_CORE)
    install(TARGETS ${NAME}
            DESTINATION share/test/feature/
            OPTIONAL
    )
endif()

if(REMOTE_TESTS)
    message(WARNING "TODO: featureTest is not yet available for remote execution")
else()
    add_test(NAME ${NAME}
        COMMAND /bin/sh -e -c "\
        trap 'killall rb-dltd' EXIT
        export ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_SOURCE_DIR}/etc/dlt
        export PROCESSIDENTIFIER=rb_dltd
        ${CMAKE_SOURCE_DIR}/_dep_Linux_native/usr/dev-aap-dlt/bin/rb-dltd \
            -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf &
        sh ${CMAKE_CURRENT_SOURCE_DIR}/qualification_test.sh -i 1")

    set(FEATURETEST_ENV
        LD_LIBRARY_PATH=${CMAKE_SOURCE_DIR}/_dep_build_Linux_native/usr/lib/x86_64-linux-gnu:${CMAKE_SOURCE_DIR}/_dep_build_Linux_native/usr/lib
        DLT_RECEIVE_PATH=${CMAKE_SOURCE_DIR}/_dep_build_Linux_native/dev-aap-dlt/src/console/dlt-receive
        DLT_CONVERT_PATH=${CMAKE_SOURCE_DIR}/_dep_build_Linux_native/dev-aap-dlt/src/console/dlt-convert
        PROCESSIDENTIFIER=rb_dm
        )

    set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${FEATURETEST_ENV}")
    set_tests_properties(${NAME} PROPERTIES TIMEOUT 30)

    set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION
    "Start testFeature.*\
loop nr: 0.*\
Start testLoglevel.*\
loop nr: 0.*\
Start testLogger.*\
loop nr: 0.*\
Start testPerformance.*\
loop nr: 0.*\
Start testPerformanceDLTdirect.*\
loop nr: 0.*\
Start testLoggingFile.*\
loop nr: 0.*\
Exiting DLT daemon due to signal: Terminated.*\
")
endif()
