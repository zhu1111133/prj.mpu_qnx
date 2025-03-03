#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (fgctrl
           src/FuncGroupRequest.cpp
           src/FuncGroupRequestContainer.cpp
           src/FuncGroupController.cpp)

add_library (EXM::FGCTRL ALIAS fgctrl)

target_include_directories(fgctrl PUBLIC ./inc/)

target_link_libraries(fgctrl EXM::FGM EXM::FGCHNL EXM::MSM EXM::UTILS)
