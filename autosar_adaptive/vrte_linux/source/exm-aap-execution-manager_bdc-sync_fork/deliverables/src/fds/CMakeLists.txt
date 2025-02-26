#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library(fds
            src/ProcessFdInfo.cpp
            src/FileDescriptorServer.cpp)

add_library (EXM::FDS ALIAS fds)

target_link_libraries(fds
                        EXM::UTILS
                        EXM::REP
                     )

target_include_directories(fds PUBLIC ./inc/)
target_include_directories(fds PRIVATE .)
