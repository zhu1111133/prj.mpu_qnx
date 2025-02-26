#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME CustomTypes_BT)
add_executable(${NAME} ${NAME}.cpp)

target_link_libraries(${NAME}
    PRIVATE
        rb-aralog-if
)

target_include_directories(${NAME}
    PRIVATE
        ${core-types_INCLUDE_DIRS}
        ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
)

log_bt(${NAME})

set (TEST_BT "${CMAKE_SOURCE_DIR}/data")
add_test(${NAME} ${NAME} "--gtest_output=xml:${TEST_BT}/${NAME}.xml")

target_compile_options(${NAME} PRIVATE ${COMPILER_FLAGS})
