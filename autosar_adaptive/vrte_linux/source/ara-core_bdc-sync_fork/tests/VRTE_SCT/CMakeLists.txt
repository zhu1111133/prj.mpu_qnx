#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © [2019-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================


find_package(GTest REQUIRED)
find_library(GMOCK gmock)

# SCT test target addition helper macro
macro(core_sct test_name)
    message( STATUS "Generating ${target_name}: ${CMAKE_CURRENT_SOURCE_DIR}" )

    install(TARGETS ${test_name}
	        RUNTIME DESTINATION share/test/VRTE_SCT/${PROJECT_NAME}
	        COMPONENT SCT
    )

    # Add test as a dependency to the SCT build target
    add_dependencies(build_SCT ${test_name})
endmacro()

add_subdirectory(InitDeinit_SCT)
add_subdirectory(Future_SCT)
