#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# (c) 2024 by ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

# Build the Future_Promise_CT test binary
set(CT_NAME Future_Promise_CT)

add_executable(${CT_NAME} ${CT_NAME}.cpp)

target_link_libraries(${CT_NAME}
    PRIVATE
        ara::core
    )
    
target_include_directories(${CT_NAME}
    PRIVATE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
)
    
core_ct(${CT_NAME})


# Build the Future_Promise_Memory_Consumption_CT test binary
set(CT_NAME Future_Promise_Memory_Consumption_CT)

add_executable(${CT_NAME} ${CT_NAME}.cpp)

target_link_libraries(${CT_NAME}
    PRIVATE
        ara::core
    )
    
target_include_directories(${CT_NAME}
    PRIVATE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
)
    
core_ct(${CT_NAME})


# Build the Future_Promise_Memory_Requirement_CT test binary
set(CT_NAME Future_Promise_Memory_Requirement_CT)

add_executable(${CT_NAME} ${CT_NAME}.cpp)

target_link_libraries(${CT_NAME}
    PRIVATE
        ara::core
        GTest::Main
    )
    
target_include_directories(${CT_NAME}
    PRIVATE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
)
    
core_ct(${CT_NAME})
