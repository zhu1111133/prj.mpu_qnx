#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library ( ldr
                src/LoaderDependency.cpp
                src/Instance.cpp
                src/StateMachine.cpp
            )

add_library (EXM::LDR ALIAS ldr)

target_link_libraries(ldr
                        EXM::UTILS
                        EXM::LOG
                     )

target_include_directories(ldr PUBLIC ${EM_APPL}/deliverables/inc/)
target_include_directories(ldr PRIVATE ${EM_APPL}/deliverables/src/log/inc/)
target_include_directories(ldr PUBLIC ${EM_APPL}/deliverables/src/config_loader/inc/)
target_include_directories(ldr PUBLIC  ./inc/)
target_include_directories(ldr PRIVATE ./src/)

if(TARGET exm_state_client)
    install(DIRECTORY inc/ DESTINATION include COMPONENT exm_state_client)
elseif(TARGET exm_execution_client)
    install(DIRECTORY inc/ DESTINATION include COMPONENT exm_execution_client)
endif()