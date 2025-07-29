#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2019-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

# Test for ara::core::noncompliant::InstanceSpecifier, shall be deprecated in future
coretypes_ut(NAME "InstanceSpecifier_Deprecated_UT"
    SRC
    InstanceSpecifier_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
)

# Test for ara::core::autosar::InstanceSpecifier
coretypes_ut(NAME "InstanceSpecifier_Autosar_UT"
    SRC
    InstanceSpecifier_UT.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
)

target_compile_definitions(InstanceSpecifier_Autosar_UT PRIVATE SAFE_INSTANCESPECIFIER=1)
