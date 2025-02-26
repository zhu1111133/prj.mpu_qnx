# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

file(RELATIVE_PATH UT_NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_UT ${CMAKE_CURRENT_SOURCE_DIR})


add_executable(${UT_NAME}
       ${UT_NAME}.cpp
       ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
)

target_include_directories(${UT_NAME} PUBLIC 
    ${PROJECT_SOURCE_DIR}/include/
    ${PROJECT_SOURCE_DIR}/src/ara/core/
)

target_compile_options(${UT_NAME} PRIVATE "-fno-exceptions")
