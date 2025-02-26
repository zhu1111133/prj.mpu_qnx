#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Create binary rb-stm-shutdown-os
add_executable(rb-stm-shutdown-os
    shutdown_handler.cpp)

target_link_libraries (rb-stm-shutdown-os PUBLIC
    log-framework-if)

install(
    TARGETS             rb-stm-shutdown-os
    ARCHIVE DESTINATION stm-project/lib
    LIBRARY DESTINATION stm-project/lib
    RUNTIME DESTINATION stm-project/bin
    OPTIONAL)

add_dependencies(stm-daemon rb-stm-shutdown-os)
