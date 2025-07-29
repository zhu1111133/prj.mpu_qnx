#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (em_base
           src/ExecutionManagerBase.cpp)

add_library (EXM::EM_BASE ALIAS em_base)

target_link_libraries(em_base
                        EXM::UTILS
                        EXM::REP
                        EXM::MFE
                        EXM::FDS
                        EXM::PRD
                        EXM::LOG
                        EXM::APL
                        EXM::APW
                        EXM::LDR
                     )

target_include_directories(em_base PUBLIC ./inc/)
target_include_directories(em_base PRIVATE .)
