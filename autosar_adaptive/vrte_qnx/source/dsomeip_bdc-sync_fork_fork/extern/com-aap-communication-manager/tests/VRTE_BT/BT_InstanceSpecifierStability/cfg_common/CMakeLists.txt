# =====================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------
#  © 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
# 
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

set(PROXIES
    "com/testing/bt/instance_specifier_stability/servicea"
    "com/testing/bt/instance_specifier_stability/serviceb"
    "com/testing/testcontroller"
)

set(SKELETONS
    "com/testing/bt/instance_specifier_stability/servicea"
    "com/testing/bt/instance_specifier_stability/serviceb"
    "com/testing/testcontroller"
)

set(ARXML_FILES
    "${ARA_HEADER}/ApplicationDesign/ApplicationDesign.arxml"
    ${TEST_CONTROLLER_INTERFACE}
)

add_vrte_comapi_library(${THIS_TEST_NAME}_common_comapi
PROXIES
    ${PROXIES}
SKELETONS
    ${SKELETONS}
ARXMLS
    ${ARXML_FILES}
GEN_SRC
    ${GEN_FOLDER}
)
