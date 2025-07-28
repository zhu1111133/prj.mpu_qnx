#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2021-2024] Robert Bosch GmbH, ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

# List of BTs
add_subdirectory(Abort_BT)
add_subdirectory(Future_BT)
add_subdirectory(InitDeinit_BT)
add_subdirectory(Mutex_BT)
add_subdirectory(PMR_BT)
add_subdirectory(TestErrorDomain_BT)

# lean BTs for heap memory profiling
add_subdirectory(lean_BT)

# Qualification test for the BanHeap shared lib
add_subdirectory(BanHeap_BT)
