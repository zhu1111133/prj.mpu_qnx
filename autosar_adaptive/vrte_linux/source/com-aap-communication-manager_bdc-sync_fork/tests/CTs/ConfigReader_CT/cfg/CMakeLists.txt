# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

############################################
# Set configuration parameters
############################################

set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "Deployment.arxml"
    "FlatCfgReader_CT.hadl")

add_vrte_flatcfg_config(${THIS_TEST_NAME}_flatcfg
    ARXMLS
        ${ARXML_FILES}
    GEN_DIR
        ${GEN_FOLDER}
    FC
        com
)

add_dependencies(${THIS_TEST_NAME} ${THIS_TEST_NAME}_flatcfg)

install(
    FILES ${GEN_FOLDER}/${FLAT_CFG_NAME}
    DESTINATION ${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/flatcfg
    COMPONENT ${THIS_TEST_NAME}
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL
    )

install(
    FILES ${GEN_FOLDER}/${FLAT_CFG_NAME}
    DESTINATION ${INSTALL_FOLDER_BASE}/${THIS_TEST_NAME}/flatcfg
    COMPONENT COM_TEST_CT
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
    EXCLUDE_FROM_ALL
    )
