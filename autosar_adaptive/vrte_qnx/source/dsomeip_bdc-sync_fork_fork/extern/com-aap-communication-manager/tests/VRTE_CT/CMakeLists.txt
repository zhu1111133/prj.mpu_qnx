# =======================================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------------------------
# @copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its
# contents to others without express authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant of a patent, utility model or design.
# =======================================================================================================

# Workaround for duplicate symbols, because we link against the lib we provide externally
# TODO: Remove this once we have link against a shared lib of pipc
add_link_options(LINKER:--allow-multiple-definition)

# Custom target "CTs" for building all Component tests
set(CURRENT_TEST_TYPE "CT")
add_custom_target(${CURRENT_TEST_TYPE}s)

# TODO Enable after another way is found to get process identifier other than the deprecated GetProcessIdentifier()
# add_subdirectory(ara_com_CT)
add_subdirectory(AraOnPipcDaemon_CT)
add_subdirectory(ByteOrder_CT)
add_subdirectory(ClientFlatbufferReader_CT)
add_subdirectory(E2E_CT)
add_subdirectory(GatewayFlatbufferReader_CT)
add_subdirectory(GeneratorNaming_CT)
add_subdirectory(Iam_Integration_CT)
add_subdirectory(MappingFtl_CT)
add_subdirectory(Proxy_CT)
add_subdirectory(sd_CT)
add_subdirectory(SecOC_CT)
add_subdirectory(Serialization_Deserialization_CT)
add_subdirectory(Skeleton_CT)
add_subdirectory(SerDes_TLV_CT)
