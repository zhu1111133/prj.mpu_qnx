#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (fgm
        src/FuncGroupManager.cpp
        src/FuncGroup.cpp
        src/FuncGroupContainer.cpp
        src/AppInstanceController.cpp)

add_library (EXM::FGM ALIAS fgm)

target_link_libraries(fgm EXM::UTILS EXM::APW EXM::REP EXM::FGA)

target_include_directories(fgm PUBLIC ./inc/)
target_include_directories(fgm PRIVATE .)
