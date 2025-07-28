#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME Logger_BT)

add_executable(${NAME} ${NAME}.cpp)

vrte_display_generating(${NAME} ${CMAKE_CURRENT_SOURCE_DIR})

target_include_directories(${NAME} PRIVATE
                            ${core-types_INCLUDE_DIRS}
                            ${PROJECT_SOURCE_DIR}/tests/common/external_mock/
                            ${PROJECT_SOURCE_DIR}/tests/common/mocklib/include
                            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
                            )

target_link_libraries(${NAME} PRIVATE
                        ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_ARA_EXEC}
                        rb-aralog-if
                        rb-aralog-core
                        ${ECUCFG_LIB_LIBRARIES}
                        ${GMOCK}
                        ${GTEST_BOTH_LIBRARIES} Threads::Threads
                        )

log_bt(${NAME})

if(REMOTE_TESTS)
    add_test(NAME ${NAME} COMMAND ${REMOTE_RUN}
        --env --libs $<TARGET_FILE_DIR:rb-aralog-core> ${REMOTE_HOST} ${REMOTE_PORT} ${REMOTE_PW} ${NAME})
else()
    add_test(NAME ${NAME} COMMAND ${NAME})
endif()
