#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2023-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

set(EXAMPLE_PROJECT "sca-analysis")

add_executable(${EXAMPLE_PROJECT}
    sca_analysis.cpp
)

target_link_libraries(${EXAMPLE_PROJECT}
    PUBLIC
        ara::core
)

# This example is only added to force the analysis of all header files during SCA, do not enable the sanitizers
# Add_Sanitizer_Options(${EXAMPLE_PROJECT})

add_test(${EXAMPLE_PROJECT} ${EXAMPLE_PROJECT})
