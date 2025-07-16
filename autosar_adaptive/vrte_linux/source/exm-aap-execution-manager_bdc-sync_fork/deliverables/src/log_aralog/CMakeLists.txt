#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================


message(STATUS "log-framework-if_LIBRARIES    : ${log-framework-if_LIBRARIES}")
message(STATUS "log-framework-if_INCLUDE_DIRS : ${log-framework-if_INCLUDE_DIRS}")


add_library ( log_aralog
              src/AraLog.cpp
            )

add_library (EXM::LOG_ARALOG ALIAS log_aralog)

target_link_libraries(log_aralog
                        EXM::LOG
                        ${log-framework-if_LIBRARIES}
                      )

# Make it position independent, because it is used in shared libraries.
set_target_properties(log_aralog PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(log_aralog PUBLIC  ./inc/)
target_include_directories(log_aralog PRIVATE ./src/)
target_include_directories(log_aralog PRIVATE ${log-framework-if_INCLUDE_DIRS})
