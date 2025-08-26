#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (apw
                src/ApplicationWorker.cpp
                src/ApplicationWorkerRequest.cpp)

add_library (EXM::APW ALIAS apw)

target_link_libraries(apw EXM::UTILS EXM::APL)

target_include_directories(apw PUBLIC ./inc/)
target_include_directories(apw PRIVATE .)
