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
        ${CMAKE_CURRENT_SOURCE_DIR}/arxmls/${ARA_HEADER}/verification_status_interfaces.arxml
    GEN_SRC
        ${GEN_DIR}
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
        ${GEN_DIR}/impl_type_verificationstatusresult.h 
        ${GEN_DIR}/impl_type_verificationstatuscontainer.h 
        ${GEN_DIR}/impl_type_overridestatus.h 
    DESTINATION include/ara/com/secoc
    COMPONENT lib.dev
)
