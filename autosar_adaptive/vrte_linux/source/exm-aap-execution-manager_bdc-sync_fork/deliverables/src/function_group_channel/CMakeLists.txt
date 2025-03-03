#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

#Channel library
add_library (fgchnl
           src/FuncGroupMessage.cpp
           src/SetStateRequestMsg.cpp
           src/GetStateRequestMsg.cpp
           src/StateResponseMsg.cpp
           src/GetExecutionErrorRequestMsg.cpp)

add_library (EXM::FGCHNL ALIAS fgchnl)

target_link_libraries(fgchnl EXM::UTILS)

#Make it position independent, because it is used in shared libraries.
set_target_properties(fgchnl PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(fgchnl PUBLIC ./inc/)
target_include_directories(fgchnl PUBLIC ${EM_APPL}/deliverables/inc/)