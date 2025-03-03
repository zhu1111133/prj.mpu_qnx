#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library ( log_slog
              src/SlogLog.cpp
            )

add_library (EXM::LOG_SLOG ALIAS log_slog)

target_link_libraries(log_slog
                        EXM::LOG)

# Make it position independent, because it is used in shared libraries.
set_target_properties(log_slog PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(log_slog PUBLIC  ./inc/)
target_include_directories(log_slog PRIVATE ./src/)
