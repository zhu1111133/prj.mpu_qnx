#=============================================================================
# C O P Y R I G H T
#-----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#=============================================================================

set(NAME Injection_BT)
add_executable(${NAME} ${NAME}.cpp)

target_link_libraries(${NAME}
    PRIVATE
        rb-aralog-if
)

log_bt(${NAME})

target_compile_options(${NAME} PRIVATE ${COMPILER_FLAGS})

cfgs_generator(
    NAME
        ${NAME}
    ARXML_PATH
        ${CMAKE_CURRENT_SOURCE_DIR}/arxml/${ARA_VERSION}
    SWCL_NAME
        swcl
    MACHINE_NAME
        ${NAME}_M
)
