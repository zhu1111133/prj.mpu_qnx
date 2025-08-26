#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (apl
        src/Notifiers.cpp
        src/Operation.cpp
        src/ApplicationInstance.cpp
        src/ApplicationLauncher.cpp
        src/Timeout.cpp)

add_library (EXM::APL ALIAS apl)

target_link_libraries( apl
                      EXM::UTILS
                      EXM::REP
                      EXM::PSN
                     )

target_include_directories(apl PUBLIC ./inc/ ../process_state_notifier/inc/)
target_include_directories(apl PRIVATE .)
