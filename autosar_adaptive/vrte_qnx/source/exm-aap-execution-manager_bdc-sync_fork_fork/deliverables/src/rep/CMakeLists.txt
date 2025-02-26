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

add_library(rep
  src/Reporter.cpp
)

add_library(EXM::REP ALIAS rep)

target_link_libraries(rep
  EXM::UTILS

  # EXM::LEGACY_CONFIG # ToDo (#35476), to be analyzed. As for now, comenting due to #35011
  EXM::PRD
)

target_include_directories(rep BEFORE PRIVATE
  ./inc/
  ../utils/inc
  ../prd_base/inc
  ../log/inc
)

if(TARGET exm_state_client)
  install(DIRECTORY inc/ DESTINATION include COMPONENT exm_state_client)
endif()

if(TARGET exm_execution_client)
  install(DIRECTORY inc/ DESTINATION include COMPONENT exm_execution_client)
  install(TARGETS rep COMPONENT exm_execution_client)
endif()