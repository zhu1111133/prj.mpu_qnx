# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

############################################
# Set configuration parameters
############################################

add_vrte_com_proc_flatcfg_config(
    ${THIS_TEST_NAME}_client_flatcfg
    SWCL
        "SWCL_1"
    ARXMLS
        "AP_SWCL.arxml"
        "Deployment.arxml"
        "ClientFlatbufferReader_CT.hadl"
        "ExecutionManifest.arxml"
        "Machine.arxml"
        "${TEST_COMMON_ARXMLS}"
    PROCS
        "clientflatbufferreader_ct_app1"
        "clientflatbufferreader_ct_app2"
        "clientflatbufferreader_ct_app3"
    GEN_DIR
        ${GEN_FOLDER}
)

install_flatbuffers(COM_TEST_CT ${GEN_FOLDER}/ ${INSTALL_FOLDER}/flatcfg)
