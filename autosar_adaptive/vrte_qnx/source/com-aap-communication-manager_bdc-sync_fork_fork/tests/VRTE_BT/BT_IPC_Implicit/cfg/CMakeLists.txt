# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

set(PROXIES
    "com/testing/bt/ipc/testuint8notification"
    "com/testing/bt/ipc/teststringnotification"
    "com/testing/bt/ipc/testmethods"
    "com/testing/bt/ipc/testfields"
    "com/testing/bt/ipc/testmanyevents"
    "com/testing/bt/ipc/testemptyinterface"
    "com/testing/bt/ipc/testemptystructnotification"
    "com/testing/bt/ipc/testemptystructfield")

set(SKELETONS
    "com/testing/bt/ipc/testuint8notification"
    "com/testing/bt/ipc/teststringnotification"
    "com/testing/bt/ipc/testemptystructnotification"
    "com/testing/bt/ipc/testmethods"
    "com/testing/bt/ipc/testfields"
    "com/testing/bt/ipc/testmanyevents"
    "com/testing/bt/ipc/testemptyinterface"
    "com/testing/bt/ipc/testemptystructfield")

set(ARXML_FILES
    "${ARA_HEADER}/BT_IPC_Service_Manifest.hadl")


############################################
# Call helper function for add & install
############################################
set(IPC_TEST "true")

comtest_add_test_controller_ipc()

setup_binary_test_gen()

#######################################################
# Install another test but with different configuration
#######################################################
set(BASE_TEST_NAME ${THIS_TEST_NAME}) 
set(THIS_TEST_NAME "${THIS_TEST_NAME}_cfg_IAM_enabled")

# Change only the install folder, and the gen add an extension one
set(INSTALL_FOLDER ${INSTALL_FOLDER}_cfg_IAM_enabled)
set(GEN_FOLDER_EX ${GEN_FOLDER}_cfg_IAM_enabled)

set(ARXML_FILES
    "${ARA_HEADER}/AP_SWCL_IAM_MODULE.arxml"
    "${ARA_HEADER}/Machine_IAM_ON.arxml"
    "${TEST_COMMON_ARXMLS}"
)

set(SWCL SWCL_1)
# We need smth in the PROCS for the iam flatcfg to be installed in _bin
# Also IAM seems to crash if there are no procs configured
set(PROCS dummy)

add_vrte_iam_proc_flatcfg_config(
    ${THIS_TEST_NAME}_iam_flatcfg
    SWCL
        ${SWCL}
    ARXMLS
        ${ARXML_FILES}
    GEN_DIR
        ${GEN_FOLDER}_cfg_IAM_enabled/flatcfg/arapipcd
    VERBOSE
)

install_test_app(${BASE_TEST_NAME}${GTEST_EXE} FS1)
install_test_app(${BASE_TEST_NAME}_app2 FS1)
install_test_app(${BASE_TEST_NAME}_app3 FS1)
install_all_gen()

add_dependencies(${BASE_TEST_NAME} ${THIS_TEST_NAME}_iam_flatcfg)
