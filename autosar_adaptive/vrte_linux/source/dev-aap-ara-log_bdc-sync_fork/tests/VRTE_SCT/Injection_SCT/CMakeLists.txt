#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME Injection_SCT)

add_executable(${NAME} ${NAME}.cpp
    ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/core/log_config_flatcfg.cpp
)
find_package(flatcfg-lib REQUIRED)
target_include_directories(${NAME}
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log
)
target_link_libraries(${NAME}
    PRIVATE
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_ARA_EXEC}
        ${log-dlt-lib_LIBRARIES}
        rb-aralog-if
)

log_sct(${NAME})

if(REMOTE_TESTS)
    add_test(NAME ${NAME} COMMAND ${REMOTE_RUN}
        --env --libs $<TARGET_FILE_DIR:rb-aralog-core> --args "localhost 3490"
        ${REMOTE_HOST} ${REMOTE_PORT} ${REMOTE_PW} ${NAME})
else()
    add_test(NAME ${NAME}
        COMMAND /bin/sh -e -c "\
        ${CMAKE_SOURCE_DIR}/_dep_Linux_native/usr/dev-aap-dlt/bin/rb-dltd \
            -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf &
            sleep 0.6 && ./Injection_SCT localhost 3490 ;
        killall rb-dltd")
endif()

set(FEATURETEST_ENV ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/)

set_tests_properties(${NAME} PROPERTIES TIMEOUT 4)
set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${FEATURETEST_ENV}")

set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION "\
ECU1 IJCT CHNG log warn V 1 \\[Warn log #1\\].*\
ECU1 IJCT CHNG log info V 1 \\[Info log #1\\].*\
ECU1 IJCT CHNG log warn V 1 \\[Warn log #2\\]")

set_tests_properties(${NAME} PROPERTIES FAIL_REGULAR_EXPRESSION
"ECU1 IJCT CHNG log info V 1 \\[Info log #2\\].*")

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL_NAME
        swcl
    MACHINE_NAME
        ${NAME}_M
)
