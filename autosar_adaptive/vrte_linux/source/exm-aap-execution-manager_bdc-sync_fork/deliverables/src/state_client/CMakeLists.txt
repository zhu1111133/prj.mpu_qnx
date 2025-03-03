#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================


###########################################################################################
###################################### Static library #####################################
add_library (state_client src/StateClient.cpp
                          src/VersionInfo_LibrbStateClient.cpp)

add_library (EXM::STATE_CLIENT ALIAS state_client)

set_target_properties(state_client PROPERTIES OUTPUT_NAME "rb-state-client"
                                              POSITION_INDEPENDENT_CODE True)

target_link_libraries(state_client EXM::UTILS EXM::FGCHNL EXM::FGCLT)

target_include_directories(state_client PUBLIC ./inc/)
target_include_directories(state_client PUBLIC ${EM_APPL}/deliverables/inc)
target_include_directories(state_client PRIVATE ${EM_APPL}/deliverables/src/state_client/inc)

###########################################################################################
###################################### Shared library #####################################
add_library (state_client_shared SHARED src/Empty.cpp)

add_library (EXM::STATE_CLIENT_SHARED ALIAS state_client_shared)

set_target_properties(state_client_shared PROPERTIES OUTPUT_NAME "rb-state-client")

target_link_libraries(state_client_shared EXM::UTILS EXM::FGCHNL EXM::FGCLT)
target_link_libraries(state_client_shared -Wl,--whole-archive EXM::STATE_CLIENT -Wl,--no-whole-archive)

target_include_directories(state_client_shared PUBLIC ./inc/)
target_include_directories(state_client_shared PUBLIC ${EM_APPL}/deliverables/inc)
target_include_directories(state_client PRIVATE ${EM_APPL}/deliverables/src/state_client/inc)


###########################################################################################
###################################### Installation #######################################
install(TARGETS state_client_shared DESTINATION lib COMPONENT state_client PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
if(TARGET exm_state_client)
install(TARGETS state_client_shared DESTINATION lib COMPONENT exm_state_client PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)
endif()