#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2019-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

find_package(GTest REQUIRED)
find_library(GMOCK gmock)

# CT test target addition helper macro
macro(core_ct test_name)
    install(TARGETS ${test_name}
	        RUNTIME DESTINATION share/test/VRTE_CT/${package_name}
	        COMPONENT CT
    )

    Add_Sanitizer_Options(${test_name})

    # Add test as a dependency to the CT build target
    add_dependencies(build_CT ${test_name})
endmacro()

add_subdirectory(Dynamic_Memory_Allocation_CT)
add_subdirectory(Fragmentation_CT)
add_subdirectory(Future_Promise_CT)
add_subdirectory(Mutex_CT)
