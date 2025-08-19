# **************************************************************************************************
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of
# its contents to others without explicit authorization is prohibited. Offenders will be held liable
# for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# **************************************************************************************************

set(BT_NAME TestErrorDomain_BT)

add_executable(${BT_NAME}
        ${BT_NAME}.cpp
    )

target_link_libraries(${BT_NAME}
    PRIVATE
        core-types
    )

target_include_directories(${BT_NAME}
    PRIVATE
    	$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/>
    )

set_target_properties(${BT_NAME} PROPERTIES CXX_STANDARD 14)

install(TARGETS ${BT_NAME}
        RUNTIME DESTINATION share/test/VRTE_BT/${PROJECT_NAME}
        COMPONENT BT
    )

# Add the test as dependency to the build target
add_dependencies(build_BT ${BT_NAME})

add_test(NAME ${BT_NAME}
         COMMAND  python3 -m pytest --junitxml=${BT_RESULT_DIR}/${BT_NAME}.xml ${CMAKE_SOURCE_DIR}/tests/VRTE_BT/${BT_NAME}
    )
