#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2019-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

coretypes_ut(NAME Utility_UT
    SRC
    Utility_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/MemoryOperations.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    )
