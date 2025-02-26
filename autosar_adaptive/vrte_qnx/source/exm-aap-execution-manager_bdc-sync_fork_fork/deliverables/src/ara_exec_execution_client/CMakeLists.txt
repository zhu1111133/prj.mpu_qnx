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
add_library(ara_exec_execution_client_shared SHARED
    ${EM_APPL}/deliverables/src/exclt/src/ExecutionClientImpl.cpp
    ${EM_APPL}/deliverables/src/exclt/src/ExecutionClientExt.cpp
    ${EM_APPL}/deliverables/src/exclt/src/ExecutionClientExtImpl.cpp
    src/ExecutionClientR2111.cpp
    src/VersionInfo_LibrbAraExec.cpp
)

add_library(EXM::ARA_EXEC_SHARED ALIAS ara_exec_execution_client_shared)

set_target_properties(ara_exec_execution_client_shared PROPERTIES OUTPUT_NAME "rb-ara-exec")

target_link_libraries(ara_exec_execution_client_shared EXM::UTILS)

target_include_directories(ara_exec_execution_client_shared BEFORE PRIVATE
    ${EM_APPL}/deliverables/src/utils/inc
    ${EM_APPL}/deliverables/src/exclt/inc
    ${EM_APPL}/deliverables/inc
    ${EM_APPL}/deliverables/src/ara_exec_execution_client/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    $<BUILD_INTERFACE:${core-types_INCLUDE_DIR}>
)

# ##########################################################################################
# ##################################### Installation #######################################
install(TARGETS ara_exec_execution_client_shared DESTINATION lib COMPONENT execution_client PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

if(TARGET exm_execution_client)
    install(TARGETS ara_exec_execution_client_shared DESTINATION lib COMPONENT exm_execution_client)
endif()