#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

file(RELATIVE_PATH UT_NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT ${CMAKE_CURRENT_SOURCE_DIR})

find_package(Threads REQUIRED)

add_executable(${UT_NAME}
    ${UT_NAME}.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
)

target_include_directories(${UT_NAME} PRIVATE ${PROJECT_SOURCE_DIR}/include)

target_link_libraries(${UT_NAME} PRIVATE Threads::Threads)

target_compile_options(${UT_NAME} PRIVATE "-fno-exceptions")
