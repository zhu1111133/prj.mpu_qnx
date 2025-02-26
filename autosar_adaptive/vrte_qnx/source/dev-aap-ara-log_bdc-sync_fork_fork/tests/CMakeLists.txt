#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2020-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

include(log-testing.cmake)

if(ENABLE_UT)
    add_subdirectory(VRTE_UT)
endif()

if(ENABLE_CT)
    add_subdirectory(VRTE_CT)
endif()

if(ENABLE_BT)
    add_subdirectory(VRTE_BT)
endif()

# TODO: The STs are behaving like System Tests - shall be migrated to SYS.4/5 area in future
# add_subdirectory(VRTE_ST)

# TODO: Migrate and automate execution of ara-log featureTest. See AZB 31039
# add_subdirectory(feature)

# TODO: Migrate and automate execution of aralog-smoketest. See AZB 31038
# add_subdirectory(smoketest)
