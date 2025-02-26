#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library ( log_printf
              src/PrintfLog.cpp
            )

add_library (EXM::LOG_PRINTF ALIAS log_printf)

target_link_libraries(log_printf
                        EXM::LOG)

# Make it position independent, because it is used in shared libraries.
set_target_properties(log_printf PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(log_printf PUBLIC  ./inc/)
target_include_directories(log_printf PRIVATE ./src/)
