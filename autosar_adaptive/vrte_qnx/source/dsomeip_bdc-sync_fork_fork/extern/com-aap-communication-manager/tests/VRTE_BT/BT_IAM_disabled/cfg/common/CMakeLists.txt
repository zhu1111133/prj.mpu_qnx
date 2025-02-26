#=====================================================================================
# C O P Y R I G H T
#-------------------------------------------------------------------------------------
# © 2024 ETAS GmbH. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
#=====================================================================================

set(PROXIES
    "com/testing/bt/iam_disabled/testevent"
    "com/testing/bt/iam_disabled/testeventmixed"
    "com/testing/bt/iam_disabled/testmethodsmixed"
    "com/testing/bt/iam_disabled/testfieldsmixed"
    "com/testing/bt/iam_disabled/testdummyinterface")

set(SKELETONS
    "com/testing/bt/iam_disabled/testevent"
    "com/testing/bt/iam_disabled/testeventmixed"
    "com/testing/bt/iam_disabled/testmethodsmixed"
    "com/testing/bt/iam_disabled/testfieldsmixed"
    "com/testing/bt/iam_disabled/testdummyinterface")

set(ARXML_FILES
    "BT_IAM_disabled_Service_Manifest.arxml"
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
