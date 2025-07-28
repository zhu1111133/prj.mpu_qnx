#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (prd_base
        src/ProcessDriverBase.cpp
        src/ExecInfo.cpp
        src/StateReporter.cpp
        src/StateNotification.cpp
        )

add_library (EXM::PRD_BASE ALIAS prd_base)

target_link_libraries(prd_base 
                        EXM::APL
                        EXM::UTILS
                        EXM::REP
                        EXM::FDS
                        EXM::LDR
                        EXM::EXCLT
                     )

target_compile_definitions(prd_base PUBLIC EXM_AR_VERSION_${AR_VERSION}=1)
target_include_directories(prd_base PUBLIC  ./inc/)
target_include_directories(prd_base PRIVATE ./src/)