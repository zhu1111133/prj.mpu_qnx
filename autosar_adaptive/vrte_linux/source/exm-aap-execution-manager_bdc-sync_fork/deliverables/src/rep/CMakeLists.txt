#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (rep
        src/Reporter.cpp
        )

add_library (EXM::REP ALIAS rep)

target_link_libraries( rep
                        EXM::UTILS
                        # EXM::LEGACY_CONFIG    # ToDo (#35476), to be analyzed. As for now, comenting due to #35011
                        EXM::PRD
                     )

target_include_directories(rep PUBLIC ./inc/)
target_include_directories(rep PRIVATE .)

if(TARGET exm_state_client)
  install(DIRECTORY inc/ DESTINATION include COMPONENT exm_state_client)
endif()
if(TARGET exm_execution_client)
  install(DIRECTORY inc/ DESTINATION include COMPONENT exm_execution_client)
  install(TARGETS rep COMPONENT exm_execution_client)
endif()