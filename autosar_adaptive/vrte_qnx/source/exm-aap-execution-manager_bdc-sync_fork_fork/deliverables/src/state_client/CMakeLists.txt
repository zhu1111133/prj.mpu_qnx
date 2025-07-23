# =====================================================================================
# C O P Y R I G H T
# -------------------------------------------------------------------------------------
# © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# =====================================================================================

# ##################################### Shared library #####################################
add_library(state_client_shared SHARED
    src/StateClient.cpp
    src/VersionInfo_LibrbStateClient.cpp
)

add_library(EXM::STATE_CLIENT_SHARED ALIAS state_client_shared)

set_target_properties(state_client_shared PROPERTIES OUTPUT_NAME "rb-state-client")

target_link_libraries(state_client_shared EXM::UTILS EXM::FGCLT)

target_include_directories(state_client_shared BEFORE PRIVATE
    ${EM_APPL}/deliverables/src/state_client/inc/
    ${EM_APPL}/deliverables/inc
    ${EM_APPL}/deliverables/src/utils/inc
    ${EM_APPL}/deliverables/src/function_group_client/inc
    ${EM_APPL}/deliverables/src/ses_reporter/inc
)

# ##########################################################################################
# ##################################### Installation #######################################
install(TARGETS state_client_shared DESTINATION lib COMPONENT exm_state_client PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
