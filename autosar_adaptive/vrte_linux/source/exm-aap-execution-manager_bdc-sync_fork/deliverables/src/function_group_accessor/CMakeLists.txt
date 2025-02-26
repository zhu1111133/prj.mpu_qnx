#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

add_library (fga INTERFACE)
add_library (EXM::FGA ALIAS fga)
target_link_libraries(fga INTERFACE EXM::UTILS)
target_include_directories(fga INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/inc")
