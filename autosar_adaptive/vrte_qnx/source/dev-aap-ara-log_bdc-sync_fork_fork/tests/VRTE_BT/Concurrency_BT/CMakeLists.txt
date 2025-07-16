#=============================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------
# (c) 2019-2024 by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION.
# Any unauthorized copy, use or distribution is an offensive act against international
# law and may be prosecuted under federal law. Its content is company confidential.
#=============================================================================================

set(NAME Concurrency_BT)
add_executable(${NAME} Concurrency_BT.cpp Concurrency_BT.h)

target_link_libraries(${NAME}
    PRIVATE
        ${CMAKE_THREAD_LIBS_INIT}
        rb-aralog-if
)

target_include_directories(${NAME} PRIVATE
                            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
)

log_bt(${NAME})

set(CONCURRENCY_ENV
    ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_SOURCE_DIR}/etc/
)

if(STRIP_TEST)
    add_custom_command(TARGET ${NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${NAME}> ${CMAKE_CURRENT_BINARY_DIR}/${NAME}.debug
        COMMAND ${CMAKE_OBJCOPY} --strip-debug $<TARGET_FILE:${NAME}>)
endif()

add_test(NAME ${NAME} COMMAND /bin/sh -e -c "./${NAME} | head -n10000")
set_tests_properties(${NAME} PROPERTIES TIMEOUT 2)

set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${CONCURRENCY_ENV}")

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL_NAME
        swcl
)
