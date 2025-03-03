# =================================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------------------
# @copyright (c) 2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its
# contents to others without express authorization is prohibited. Offenders will be held liable for
# the payment of damages. All rights reserved in the event of the grant of a patent, utility model
# or design.
# =================================================================================================

set(GEN_FOLDER "${CMAKE_CURRENT_BINARY_DIR}/_gen")

add_vrte_comapi_library(${THIS_TEST_NAME}_comapi
    PROXIES
        "com/testing/ct/serdes/tlv/istructtlvfixedlengthfield_ct"
        "com/testing/ct/serdes/tlv/istructtlvdynamiclengthfield_ct"
    SKELETONS
        "com/testing/ct/serdes/tlv/istructtlvfixedlengthfield_ct"
        "com/testing/ct/serdes/tlv/istructtlvdynamiclengthfield_ct"
    ARXMLS
        "${ARA_HEADER}/IAppCT_SerDesProps.arxml"
        "${ARA_HEADER}/project_ServiceInstanceManifest.arxml"
        # "${ARA_HEADER}/SerDes_TLV_CT_Service_Manifest.arxml"
        "${ARA_HEADER}/SerDes_TLV_CT_Service_Manifest.hadl"
    GEN_SRC
        ${GEN_FOLDER}
)
