#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
# All rights reserved.
#
# This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
# unauthorized copy, use or distribution is an offensive act against
# international law and may be prosecuted under federal law. Its content is
# company confidential.
#=============================================================================

############################################
# Set configuration parameters
############################################

set(PROXIES
    "aubist/com_app/radarswcinterface"
    )

set(SKELETONS
    "aubist/com_app/radarswcinterface"
    )

set(DSOMEIP_FILES_FS1
    "MachineDesign_MA1_someip.json"
    )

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
    "${ARA_HEADER}/IpcDeployment/SoftwareCluster.arxml"
    "${ARA_HEADER}/IpcDeployment/ExecutionManifest.arxml")

    set(SWCL SoftwareCluster_1)
    set(PROCS process_radar_app1 process_radar_app2 process_fusion_app1 process_fusion_app2)

############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_int_test_gen()
