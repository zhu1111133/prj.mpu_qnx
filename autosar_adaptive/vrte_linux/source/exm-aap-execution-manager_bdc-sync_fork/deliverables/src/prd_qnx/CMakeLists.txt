#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (prd_qnx
        src/ProcessDriver.cpp
        src/ProcessLimitDriver.cpp
        src/ResourceGroupMgmt.cpp
        )

add_library (EXM::PRD ALIAS prd_qnx)

target_link_libraries(prd_qnx 
                        EXM::PRD_BASE
                     )

target_include_directories(prd_qnx PRIVATE ${EM_APPL}/deliverables/inc/)  
target_include_directories(prd_qnx PUBLIC  ./inc/)
target_include_directories(prd_qnx PRIVATE ./src/)
