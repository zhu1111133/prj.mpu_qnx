# =====================================================================================
#  C O P Y R I G H T
# -------------------------------------------------------------------------------------
#  Copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
# 
#  The reproduction, distribution and utilization of this file as
#  well as the communication of its contents to others without express
#  authorization is prohibited. Offenders will be held liable for the
#  payment of damages. All rights reserved in the event of the grant
#  of a patent, utility model or design.
# =====================================================================================

set(ARXML_FILES
    "../../tools/ftl_coverage/cfg/config.arxml"
    "../../tools/ftl_coverage/cfg/config0.arxml")
set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

add_vrte_comapi_library(ftl_sca_coverage
    SKELETONS 
        "config/interface1"
        "config/interface2"
        "config/interface3"
        "config/interface4"
        "config/interface5"
        "config/interface6"
    PROXIES 
        "config/interface1"
        "config/interface2"
        "config/interface3"
        "config/interface4"
        "config/interface5"
        "config/interface6"
    ARXMLS
        ${ARXML_FILES}
    GEN_SRC
        ${GEN_FOLDER}
)

set_target_properties(ftl_sca_coverage PROPERTIES EXCLUDE_FROM_ALL OFF)

target_include_directories(ftl_sca_coverage PUBLIC include)

# Add dependency towards SW_BIN so that it's built for the SCA scan
add_dependencies(SW_BIN ftl_sca_coverage)
# Add dependency towards the gateway so that it's built for the SCA scan in the gateway pipeline
add_dependencies(someip_domain_gateway ftl_sca_coverage)
