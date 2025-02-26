#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# (c) 2023-2024 by ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

set(CT_NAME Fragmentation_CT)

if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
add_executable(${CT_NAME}
        ${CT_NAME}.cpp
    )
#    target_compile_options(${CT_NAME} PRIVATE -g -O0)
#    target_link_options(${CT_NAME} PRIVATE -O0)
else()
    add_executable(${CT_NAME}
        dummy.cpp
)
endif()
    
target_link_libraries(${CT_NAME}
    PRIVATE
        ara::core
    )
    
target_include_directories(${CT_NAME}
    PRIVATE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
)
    
core_ct(${CT_NAME})

# Support for running the CTs with ctest on Native Linux build
add_test(${CT_NAME} ${CT_NAME})
