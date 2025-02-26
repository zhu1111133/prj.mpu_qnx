#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (fgclt
           src/FuncGroupClient.cpp
           src/FuncGroupJob.cpp
           src/FuncGroupClientRequestHandler.cpp
           src/FuncGroupClientResponseHandler.cpp)

add_library (EXM::FGCLT ALIAS fgclt)

#Make it position independent, because it is used in shared libraries.
set_target_properties(fgclt PROPERTIES POSITION_INDEPENDENT_CODE True)

target_link_libraries(fgclt EXM::UTILS EXM::FGCHNL)

target_include_directories(fgclt PUBLIC ./inc/)
target_include_directories(fgclt PUBLIC ${EM_APPL}/deliverables/inc/)