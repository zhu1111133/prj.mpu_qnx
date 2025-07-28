#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_BT ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(${NAME}
    ${NAME}.cpp
)

if(${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
    target_compile_definitions(${NAME} PRIVATE EXP_ALLO=2)
else()
    target_compile_definitions(${NAME} PRIVATE EXP_ALLO=3)
endif()

target_include_directories(${NAME}
    PRIVATE
    	$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
)

target_link_libraries(${NAME}
    PRIVATE
        ara::core
        GTest::gmock_main
)

install(TARGETS ${NAME}
    RUNTIME DESTINATION share/test/VRTE_BT/${package_name}
    COMPONENT BT
)

Add_Sanitizer_Options(${NAME})

add_test(${NAME} ${NAME} "--gtest_output=xml:${BT_RESULT_DIR}/${NAME}.xml")

# Add a dependency to the BT build target
add_dependencies(build_BT ${NAME})
