#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME LoggingWithDefaultConfig_BT)

add_executable(${NAME} ${NAME}.cpp)

target_include_directories(${NAME} PRIVATE
                            ${PROJECT_SOURCE_DIR}/src/bosch/vrte/log/
)

target_link_libraries(${NAME}
    PRIVATE
        rb-aralog-if
)

log_bt(${NAME})
