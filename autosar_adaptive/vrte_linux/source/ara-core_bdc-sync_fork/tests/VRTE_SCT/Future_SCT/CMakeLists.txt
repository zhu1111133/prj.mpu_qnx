#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_SCT ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(${NAME}
    ${NAME}.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
)

target_include_directories(${NAME}
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
        ${GTEST_INCLUDE_DIRS}
)

target_link_libraries(${NAME}
    PRIVATE
        GTest::gtest_main
        GTest::gmock_main
)

core_sct(${NAME})
