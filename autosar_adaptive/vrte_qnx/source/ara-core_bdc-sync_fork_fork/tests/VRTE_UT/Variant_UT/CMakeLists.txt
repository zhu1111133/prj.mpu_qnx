#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2019-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

set(UT_NAME "Variant_UT")

coretypes_ut(NAME ${UT_NAME}
    SRC
    ${UT_NAME}.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
    )

# TODO: Enable the commented lines below once AZB #73237 is being worked on

# set(UT_NAME "SpecificationCompliantVariant_UT")

#coretypes_ut(NAME ${UT_NAME}
#    SRC
#    Variant_ctor_UT.cpp
#    Variant_assignments_UT.cpp
#    ${PROJECT_SOURCE_DIR}/src/ara/core/abort.cpp
#    ${PROJECT_SOURCE_DIR}/src/ara/core/extension/mutex.cpp
#    )

#set_target_properties(${UT_NAME} PROPERTIES CXX_STANDARD 17)
