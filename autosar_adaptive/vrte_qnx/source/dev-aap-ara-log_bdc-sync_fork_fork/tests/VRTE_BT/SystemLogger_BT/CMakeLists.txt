#============================================================================
# C O P Y R I G H T
#----------------------------------------------------------------------------
# (c) 2024 by ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# This file is property of ETAS GmbH and DENSO CORPORATION. Any unauthorized
# copy, use or distribution is an offensive act against international law and
# may be prosecuted under federal law. Its content is company confidential.
#============================================================================

set(NAME SystemLogger_BT)

add_executable(${NAME} ${NAME}.cpp)

vrte_display_generating(${NAME} ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${NAME} PRIVATE
                        Threads::Threads
                        $<$<PLATFORM_ID:QNX>:slog2>
                        )

log_bt(${NAME})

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

add_test(NAME ${NAME} COMMAND ${NAME})
