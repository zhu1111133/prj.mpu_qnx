#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# Create binary rb-stm-dummy-fg-app
add_executable(rb-stm-dummy-fg-app
    dummyapp.cpp)

target_link_libraries(rb-stm-dummy-fg-app PUBLIC
    log-framework-if
    execution-manager)

install(
    TARGETS             rb-stm-dummy-fg-app
    ARCHIVE DESTINATION share/dummy-fg-app/lib
    LIBRARY DESTINATION share/dummy-fg-app/lib
    RUNTIME DESTINATION share/dummy-fg-app/bin
    OPTIONAL)

add_dependencies(stm-daemon rb-stm-dummy-fg-app)
