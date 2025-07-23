# @copyright : 2022 Robert Bosch GmbH. All rights reserved.

set(GEN_DIR ${CMAKE_CURRENT_BINARY_DIR}/_gen)

add_vrte_comapi_library(com_secoc_comapi
    PROXIES
        "ara/com/secoc/verificationstatus"
        "ara/com/secoc/verificationstatusconfigurationbydataid"
        "ara/com/secoc/verificationstatusconfigurationbyfreshnessid"
    SKELETONS
        "ara/com/secoc/verificationstatus"
        "ara/com/secoc/verificationstatusconfigurationbydataid"
        "ara/com/secoc/verificationstatusconfigurationbyfreshnessid"
    ARXMLS
        ${SW_CLUSTER_DUMMY_ARXML}
        ${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/com-communication-manager-verification_status_interfaces.arxml
    GEN_SRC
        ${GEN_DIR}
)

add_vrte_com_proc_flatcfg_config(
    gateway_comclient_flatbuff
    SWCL
        "SWCL_1"
    ARXMLS
        "${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/AP_SWCL.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/comon_elements.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/executables.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/instance_mappings.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/com-communication-manager-secoc_deployment.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/com-communication-manager-verification_status_interfaces.arxml"
    PROCS
        "com_sipgateway"
    GEN_DIR
        ${GEN_DIR}/flatcfg
)

install(
    DIRECTORY ${GEN_DIR}/
    DESTINATION include
    COMPONENT lib.dev
    FILES_MATCHING 
    PATTERN "*_proxy.h" 
    PATTERN "*_common.h"
)
   
install(
    FILES 
        ${GEN_DIR}/ara/com/secoc/impl_type_verificationstatusresult.h 
        ${GEN_DIR}/ara/com/secoc/impl_type_verificationstatuscontainer.h 
        ${GEN_DIR}/ara/com/secoc/impl_type_overridestatus.h 
    DESTINATION include/ara/com/secoc
    COMPONENT lib.dev
)

# Install only relevant arxmls
install(
    FILES 
        "${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/com-communication-manager-verification_status_interfaces.arxml"
        "${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/com-communication-manager-secoc_deployment.arxml"
    DESTINATION "share/arxmls/base"
    COMPONENT lib.dev
)
