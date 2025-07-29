#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME DisableLogging_SCT)

add_executable(${NAME} ${NAME}.cpp)

target_include_directories(${NAME}
    PRIVATE
        ${log-dlt-lib_INCLUDE_DIRS}
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
)

target_link_libraries(${NAME}
    PRIVATE
        ${ECUCFG_LIB_LIBRARIES}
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
        echo ${ECUCFG_ENV_VAR_ROOTFOLDER}
        ${CMAKE_SOURCE_DIR}/_dep_Linux_native/usr/dev-aap-dlt/bin/rb-dltd \
            -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf &

        sleep 0.6 &&
        if [ ${ARA_VERSION} = ar-21-11 ]; then ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config_dltd;fi

        echo ${ECUCFG_ENV_VAR_ROOTFOLDER} &&
        ./${NAME} localhost 3490 ;

        killall rb-dltd")
endif()

set(DISABLELOGGING_ENV ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config)
set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${DISABLELOGGING_ENV}")

set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION "\
ECU1 DLCT AAAA log warn V 1 \\[Warn log #0\\].*\
ECU1 DLCT AAAA log info V 1 \\[Info log #0\\].*")

set_tests_properties(${NAME} PROPERTIES FAIL_REGULAR_EXPRESSION "\
ECU1 DLCT AAAA log debug V 1 \\[Debug log #0\\];\
ECU1 DLCT CHNG log warn V 1 \\[Warn log #1\\];\
ECU1 DLCT CHNG log info V 1 \\[Info log #1\\]:\
ECU1 DLCT CHNG log debug V 1 \\[Debug log #1\\];\
ECU1 DLCT CHNG log warn V 1 \\[Warn log #2\\];\
ECU1 DLCT CHNG log info  V 1 \\[Info log #2\\];\
ECU1 DLCT CHNG log debug V 1 \\[Debug log #2\\]")

set_tests_properties(${NAME} PROPERTIES TIMEOUT 30)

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
