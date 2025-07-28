# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

############################################
# Set configuration parameters
############################################

set(ARXML_FILES
    "AP_SWCL.arxml"
    "Deployment.arxml"
    "GatewayFlatbufferReader_CT.hadl"
    "${TEST_COMMON_ARXMLS}")

add_vrte_flatcfg_config(${THIS_TEST_NAME}_flatcfg
    ARXMLS
        ${ARXML_FILES}
    GEN_DIR
        ${GEN_FOLDER}/gatewayflatbufferreader_ct_app1
    FC
        com
)

install_flatbuffers(COM_TEST_CT ${GEN_FOLDER}/ ${INSTALL_FOLDER}/flatcfg)
