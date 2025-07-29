#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

set(BT_NAME TestErrorDomain_BT)

add_executable(${BT_NAME}
        ${BT_NAME}.cpp
    )

target_link_libraries(${BT_NAME}
    PRIVATE
        ara::core
    )

install(TARGETS ${BT_NAME}
        RUNTIME DESTINATION share/test/VRTE_BT/${package_name}
        COMPONENT BT
    )

Add_Sanitizer_Options(${BT_NAME})

# Enable ctest execution for the Native Linux build
add_test(${BT_NAME} ${BT_NAME})

# Add a dependency to the BT build target
add_dependencies(build_BT ${BT_NAME})
