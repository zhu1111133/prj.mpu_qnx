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
    "com/bosch/vrte/com/it/short_interval/vectordataeventtcp"
    "com/bosch/vrte/com/it/short_interval/vectordataeventudp"
    "com/bosch/vrte/com/it/short_interval/opstatenotifier"
    )

set(SKELETONS
    "com/bosch/vrte/com/it/short_interval/vectordataeventtcp"
    "com/bosch/vrte/com/it/short_interval/vectordataeventudp"
    "com/bosch/vrte/com/it/short_interval/opstatenotifier"
    )

set(DSOMEIP_FILES_FS1
    "Machine_IT_ShortInterval_FS1_someip.json"
    )

set(DSOMEIP_FILES_FS2
    "Machine_IT_ShortInterval_FS2_someip.json")

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "${ARA_HEADER}/IT_ShortInterval_ServiceManifest.arxml"
    "${ARA_HEADER}/VectorDataEvent_SerializationProps.arxml"
    "${ARA_HEADER}/Machine_IT_ShortInterval_FS1.arxml"
    "${ARA_HEADER}/Machine_IT_ShortInterval_FS2.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")


############################################
# Call helper function for add & install
############################################
set(IPC_TEST "false")

setup_int_test_gen()
