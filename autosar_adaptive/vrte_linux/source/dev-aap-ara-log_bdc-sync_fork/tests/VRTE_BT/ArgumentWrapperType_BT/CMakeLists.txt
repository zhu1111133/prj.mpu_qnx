# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================

set(BT_NAME ArgumentWrapperType_BT)
add_executable(${BT_NAME} ${BT_NAME}.cpp)

target_include_directories(${BT_NAME} PRIVATE
                           ${core-types_INCLUDE_DIRS}
                           ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
)

target_link_libraries(${BT_NAME}
    PRIVATE
        ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_ARA_EXEC}
        rb-aralog-if
        ${ECUCFG_LIB_LIBRARIES}
        ${GMOCK}
        ${GTEST_BOTH_LIBRARIES}
        Threads::Threads
)

log_bt(${BT_NAME})

if(REMOTE_TESTS)
    add_test(NAME ${BT_NAME} COMMAND ${REMOTE_RUN} ${REMOTE_HOST} ${REMOTE_PORT} ${REMOTE_PW} ${NAME})
else()
    add_test(NAME ${BT_NAME} COMMAND ${BT_NAME})
endif()

set_tests_properties(${BT_NAME} PROPERTIES TIMEOUT 30)

target_compile_options(${BT_NAME} PRIVATE ${COMPILER_FLAGS})
