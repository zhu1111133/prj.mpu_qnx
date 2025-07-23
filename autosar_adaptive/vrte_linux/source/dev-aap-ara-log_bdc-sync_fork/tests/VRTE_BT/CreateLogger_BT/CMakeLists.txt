#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME CreateLogger_BT)
add_executable(${NAME} ${NAME}.cpp)

target_include_directories(${NAME}
    PRIVATE
        ${log-dlt-lib_INCLUDE_DIRS}
)

target_link_libraries(${NAME}
    PRIVATE
        ${log-dlt-lib_LIBRARIES}
        rb-aralog-if
)

log_bt(${NAME})

target_compile_options(${NAME} PRIVATE ${COMPILER_FLAGS})

if(REMOTE_TESTS)
    add_test(NAME ${NAME} COMMAND ${REMOTE_RUN}
        --env --libs $<TARGET_FILE_DIR:rb-aralog-core> --args "localhost 3490"
        ${REMOTE_HOST} ${REMOTE_PORT} ${REMOTE_PW} ${NAME})
else()
    add_test(NAME ${NAME}
        COMMAND /bin/sh -e -c "\
        ${CMAKE_SOURCE_DIR}/_dep_Linux_native/usr/dev-aap-dlt/bin/rb-dltd \
            -c ${CMAKE_CURRENT_SOURCE_DIR}/dlt.conf &
            sleep 0.6 && ./${NAME} localhost 3490 ;
        killall rb-dltd")
endif()


set(LOADINGECUCFG_ENV
    LD_LIBRARY_PATH=${CMAKE_SOURCE_DIR}/_dep_build_Linux_native/usr/lib/x86_64-linux-gnu:${CMAKE_SOURCE_DIR}/_dep_build_Linux_native/usr/lib
    ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/
)

set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${LOADINGECUCFG_ENV}")

set_tests_properties(${NAME} PROPERTIES PASS_REGULAR_EXPRESSION "\
CreateLogContext: ara::log::CreateLogger\\(CN_0\\) used before ara::core::Initialize\\(\\), logging configuration could be wrong..*\
CreateLogContext: ara::log::CreateLogger\\(CN_1\\) used before ara::core::Initialize\\(\\), logging configuration could be wrong..*")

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
