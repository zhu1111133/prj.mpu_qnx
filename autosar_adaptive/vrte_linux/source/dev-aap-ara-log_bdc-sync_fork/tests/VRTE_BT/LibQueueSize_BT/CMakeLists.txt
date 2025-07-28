#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

## Common build and test
function(setup NAME CONFIG_PATH)
    add_executable(${NAME} ${NAME}.cpp)

    target_include_directories(${NAME} PRIVATE
                               ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log
    )

    target_link_libraries(${NAME} PRIVATE
                          rb-aralog-if
                          ${GMOCK}
                          ${GTEST_BOTH_LIBRARIES}
    )

    log_bt(${NAME})

    set(LIBQUEUESIZE_ENV
        ECUCFG_ENV_VAR_ROOTFOLDER=${CMAKE_CURRENT_BINARY_DIR}/flatcfg/${NAME}_config/
    )

    if(STRIP_TEST)
        add_custom_command(TARGET ${NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:${NAME}> ${CMAKE_CURRENT_BINARY_DIR}/${NAME}.debug
            COMMAND ${CMAKE_OBJCOPY} --strip-debug $<TARGET_FILE:${NAME}>)
    endif()

    if(REMOTE_TESTS)
        add_test(NAME ${NAME} COMMAND ${REMOTE_RUN} ${REMOTE_HOST} ${REMOTE_PORT} ${REMOTE_PW} ${NAME})
    else()
        add_test(NAME ${NAME} COMMAND ${NAME})
    endif()
    set_tests_properties(${NAME} PROPERTIES TIMEOUT 2)

    set_tests_properties(${NAME} PROPERTIES ENVIRONMENT "${LIBQUEUESIZE_ENV}")

    target_compile_options(${NAME} PRIVATE ${COMPILER_FLAGS})

    cfgs_generator(
        NAME
            ${NAME}
        ARXML_PATH
            ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${CONFIG_PATH}/${ARA_VERSION}
        SWCL_NAME
            swcl
    )

endfunction()

## Small
setup(LibQueueSize_Small_BT small)

## Large
setup(LibQueueSize_Large_BT large)
