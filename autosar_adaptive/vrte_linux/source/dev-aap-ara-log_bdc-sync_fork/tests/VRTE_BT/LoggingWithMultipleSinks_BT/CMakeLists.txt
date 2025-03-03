#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

# =============== LoggingWithMultipleSinks_BT ========================
set(NAME LoggingWithMultipleSinks_BT)

add_executable(${NAME} ${NAME}.cpp)

target_link_libraries(${NAME}
    PRIVATE
        rb-aralog-if
)

log_bt(${NAME})

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}/${NAME}
    SWCL_NAME
        swcl
    MACHINE_NAME
        ${NAME}_M
)

# =============== LoggingWithoutDltContext_BT ========================
set(NAME LoggingWithoutDltContext_BT)

add_executable(${NAME} ${NAME}.cpp)

target_link_libraries(${NAME}
    PRIVATE
        rb-aralog-if
)

log_bt(${NAME})

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}/${NAME}
    SWCL_NAME
        swcl
    MACHINE_NAME
        ${NAME}_M
)
