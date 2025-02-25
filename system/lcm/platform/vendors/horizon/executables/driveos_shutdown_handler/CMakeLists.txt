#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================
set(SHUTDOWN_OS_EXE rb-stm-shutdown-driveos)

# Create binary rb-stm-shutdown-os
add_executable(${SHUTDOWN_OS_EXE}
    shutdown_handler.cpp)

find_package(log-framework-if)

target_link_libraries(${SHUTDOWN_OS_EXE} PUBLIC
        ${log-framework-if_LIBRARIES}
        STM::OS_INFRASTRUCTURE
        )

target_include_directories(${SHUTDOWN_OS_EXE} PUBLIC
        ${log-framework-if_INCLUDE_DIRS})

#install the binary
install(
    TARGETS             rb-stm-shutdown-driveos
    RUNTIME DESTINATION /opt/app/rb-stm-shutdown-driveos/bin
    PERMISSIONS
        OWNER_EXECUTE OWNER_WRITE OWNER_READ
        GROUP_EXECUTE GROUP_READ
        WORLD_EXECUTE WORLD_READ)
