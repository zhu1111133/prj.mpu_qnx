#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# ara_exec_r1911 depends on ara core and there 1 warning there (being treated as errors)
# hence using cmake flags without -Werror flag

set (CMAKE_CXX_FLAGS "${EM_CMAKE_CXX_FLAGS_NO_WERROR}")

if(${AR_VERSION} STREQUAL "R1911")
set( SRC_ARA_EXEC_STATE_CLIENT
    src/StateClientR1911.cpp
    src/VersionInfo_LibrbStateClient.cpp
    src/FunctionGroupState.cpp
    src/FunctionGroup.cpp
    src/StateClientNotificator.cpp
    src/ErrorConversionR1911.cpp
    src/StateClientImpl.cpp
    CACHE STRING "Sources for ara_exec_state_client"
    )
elseif(${AR_VERSION} STREQUAL "R2011")
set( SRC_ARA_EXEC_STATE_CLIENT
    src/StateClientR2011.cpp
    src/VersionInfo_LibrbStateClient.cpp
    src/FunctionGroupState.cpp
    src/FunctionGroup.cpp
    src/StateClientNotificator.cpp
    src/ErrorConversionR2011.cpp
    src/StateClientImpl.cpp
    CACHE STRING "Sources for ara_exec_state_client"
    )
elseif(${AR_VERSION} STREQUAL "R2111")
set( SRC_ARA_EXEC_STATE_CLIENT
    src/StateClientR2111.cpp
    src/VersionInfo_LibrbStateClient.cpp
    src/FunctionGroupState.cpp
    src/FunctionGroup.cpp
    src/StateClientNotificator.cpp
    src/ErrorConversionR2111.cpp
    src/StateClientImpl.cpp
    CACHE STRING "Sources for ara_exec_state_client"
    )
endif()
###########################################################################################
###################################### Static library #####################################
add_library (ara_exec_state_client ${SRC_ARA_EXEC_STATE_CLIENT})
add_library (EXM::ARA_EXEC_STATE_CLIENT ALIAS ara_exec_state_client)

set_target_properties(ara_exec_state_client PROPERTIES POSITION_INDEPENDENT_CODE True)

target_link_libraries(ara_exec_state_client EXM::UTILS EXM::CFGLDR EXM::STATE_CLIENT)

target_compile_definitions(ara_exec_state_client PUBLIC EXM_AR_VERSION_${AR_VERSION}=1)

target_include_directories(ara_exec_state_client PRIVATE ${EM_APPL}/deliverables/src/ara_exec_state_client/inc)
target_include_directories(ara_exec_state_client PUBLIC  ./inc/
                                                      ${EM_APPL}/deliverables/inc/${AR_VERSION}/
                                                      $<BUILD_INTERFACE:${ARA_CORE_INCLUDE_DIR}>)



###########################################################################################
###################################### Shared library #####################################
add_library (ara_exec_state_client_shared SHARED src/Empty.cpp)
add_library (EXM::ARA_EXEC_STATE_CLIENT_SHARED ALIAS ara_exec_state_client_shared)

set_target_properties(ara_exec_state_client_shared PROPERTIES OUTPUT_NAME "rb-ara-exec-state-client")

target_link_libraries(ara_exec_state_client_shared EXM::UTILS EXM::CFGLDR state_client_shared)
target_link_libraries(ara_exec_state_client_shared -Wl,--whole-archive EXM::ARA_EXEC_STATE_CLIENT -Wl,--no-whole-archive)

target_include_directories(ara_exec_state_client_shared PRIVATE ${EM_APPL}/deliverables/src/ara_exec_state_client/inc)
target_include_directories(ara_exec_state_client_shared PUBLIC  ./inc/
                                                      ${EM_APPL}/deliverables/inc/${AR_VERSION}/
                                                      $<BUILD_INTERFACE:${ARA_CORE_INCLUDE_DIR}>)


###########################################################################################
###################################### Installation #######################################
install(TARGETS ara_exec_state_client_shared DESTINATION lib COMPONENT state_client PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

if(TARGET exm_state_client)
    install(TARGETS ara_exec_state_client_shared DESTINATION lib COMPONENT exm_state_client PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endif()