#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME RemoteSinkCustomIPC_BT)
set(APID "LFBT")
set(LOG_FILE_DIR_NAME "DLC_logTraceFilePath")

add_executable(${NAME} ${NAME}.cpp)

target_include_directories(${NAME}
    PRIVATE
        ${log-dlt-lib_INCLUDE_DIRS}
)

target_link_libraries(${NAME}
    PRIVATE
        rb-aralog-if
)

log_bt(${NAME})

add_test(NAME ${NAME}
    COMMAND /bin/sh -e -c "\
    ${CMAKE_SOURCE_DIR}/_dep_Linux_native/usr/dev-aap-dlt/bin/rb-dltd \
        -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf &
    DAEMON_PID=$!

    sleep 0.3

    echo ---CONSOLE---
    ./${NAME}

    echo ---REMOTE---
    ${CMAKE_SOURCE_DIR}/_dep_build_Linux_native/dev-aap-dlt/src/console/dlt-receive -a localhost &
    RECEIVER_PID=$!

    sleep 0.3
    kill $RECEIVER_PID
    kill $DAEMON_PID")

set(LOADINGECUCFG_ENV
    LD_LIBRARY_PATH=${CMAKE_SOURCE_DIR}/_dep_build_Linux_native/usr/lib/x86_64-linux-gnu:${CMAKE_SOURCE_DIR}/_dep_build_Linux_native/usr/lib
    ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config
)

set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${LOADINGECUCFG_ENV}")

set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION
"ECU1 DLTD INTM log info V 1 \\[ApplicationID 'RSBT' registered for PID.*, Description=RSBT_applicationDescription\\].*\
ECU1 RSBT LTOF log warn V 2 \\[Warn log # 60\\].*\
ECU1 DLTD INTM log info V 1 \\[Unregistered ApID 'RSBT'\\]")

target_compile_options(${NAME} PRIVATE ${COMPILER_FLAGS})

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
