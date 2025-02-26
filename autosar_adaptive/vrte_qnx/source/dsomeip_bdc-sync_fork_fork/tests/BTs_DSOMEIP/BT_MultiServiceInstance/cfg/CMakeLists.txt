# --------------------------------------------------------------------------
# Copyright (c) Robert Bosch GmbH, 2017. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
# --------------------------------------------------------------------------

############################################
# Set configuration parameters
############################################

set(PROXIES
    "aubist/com_app/servicecontrol"
    "aubist/com_app/testmultiserviceinstance"
    "aubist/com_app/fusionhelper")

set(SKELETONS
    "aubist/com_app/servicecontrol"
    "aubist/com_app/testmultiserviceinstance"
    "aubist/com_app/fusionhelper")

set(DSOMEIP_FILES_FS1
    "MachineDesign_MA1_someip.json")

set(DSOMEIP_FILES_FS2
    "MachineDesign_MA2_someip.json")

set(ARXML_FILES
    "${PLATFORM_TYPES_ARXML}"
    "${ARA_HEADER}/sample_machine/sample_ma2-machine_design.arxml"
    "${ARA_HEADER}/sample_machine/sample_ma1-machine_design.arxml"
    "${ARA_HEADER}/sample_app_design/com_app-design_data.arxml"
    "${ARA_HEADER}/sample_app_design/com_app-design_interface.arxml"
    "${ARA_HEADER}/sample_app_design/com_app-design.arxml"
    "${ARA_HEADER}/sample_app_deployment/com_app-interface_deployment.arxml"
    "${ARA_HEADER}/sample_app_deployment/com_fusion_app-instance.arxml"
    "${ARA_HEADER}/sample_app_deployment/com_radar_app-instance.arxml"
    "${ARA_HEADER}/sample_app_deployment/radarSwcInterface_SerializationProps.arxml"
    "${ARA_HEADER}/common_IpcDeployment/SoftwareCluster.arxml"
    "${ARA_HEADER}/common_IpcDeployment/ExecutionManifest.arxml")

set(SWCL SoftwareCluster_1)
set(PROCS process_radar_app process_fusion_app)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_int_test_gen()
