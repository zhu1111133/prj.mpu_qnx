#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

file(RELATIVE_PATH NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_BT ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(${NAME}
    ${NAME}.cpp
)

target_include_directories(${NAME}
    PRIVATE
    	$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
)

target_link_libraries(${NAME}
    PRIVATE
        ara::core
        GTest::Main
)

# Priority inversion cannot be reliably provoked when sanitizers are enabled
# Add_Sanitizer_Options(${NAME})

install(TARGETS ${NAME}
    RUNTIME DESTINATION share/test/VRTE_BT/${package_name}
    COMPONENT BT
)

# Add the test as dependency to the build target
add_dependencies(build_BT ${NAME})

# Disable ctest execution of Mutex_BT for Native Linux as prio inversion cannot be correctly simulated, leading to failure
# add_test(${NAME} ${NAME} "--gtest_output=xml:${BT_RESULT_DIR}/${NAME}.xml")
