# ==============================================================================
# C O P Y R I G H T
# ------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ==============================================================================

if(UCM_TRIGGER)
   set(UCM_TRIGGER_CPP src/UcmTriggerReceiver.cpp)
endif()

add_library(em
   src/ExecutionManagerFull.cpp
   src/StartupStateStarter.cpp
   ${UCM_TRIGGER_CPP}
   src/VersionInfo_RbExmd.cpp)

add_library(EXM::EM ALIAS em)

target_link_libraries(em
   EXM::EM_BASE
   EXM::UTILS
   EXM::MFE
   EXM::CONFIGURATION
   EXM::FGM
   EXM::FGCTRL
   EXM::FGCLT
   EXM::FGA
)

if(UCM_TRIGGER)
   target_link_libraries(em UCMS::ucm-aap-ipc_cxx)
else()
   # UCM TRIGGER for reloading EXM configuration will not be used.
endif()

target_include_directories(em PUBLIC ./inc/)
target_include_directories(em PRIVATE .)
