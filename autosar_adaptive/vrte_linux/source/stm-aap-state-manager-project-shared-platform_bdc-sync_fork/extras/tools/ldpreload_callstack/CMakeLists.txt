# //=============================================================================
# // C O P Y R I G H T
# //-----------------------------------------------------------------------------
# /// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
# //
# // The reproduction, distribution and utilization of this file as
# // well as the communication of its contents to others without express
# // authorization is prohibited. Offenders will be held liable for the
# // payment of damages. All rights reserved in the event of the grant
# // of a patent, utility model or design.
# //=============================================================================

set(LIBRARY_NAME "ldpreload_callstack")

set(LDPRELOAD_CALLSTACK_SOURCES
    ldpreload.c
    )

if (${CMAKE_SYSTEM_NAME} STREQUAL Linux)
    set (LDPRELOAD_CALLSTACK_OS_SOURCES
        backtrace_linux.c
    )
endif()

if (${CMAKE_SYSTEM_NAME} STREQUAL QNX)
    set (LDPRELOAD_CALLSTACK_OS_SOURCES
        backtrace_qnx.c
    )
endif()


add_library(
    ${LIBRARY_NAME} SHARED
    ${LDPRELOAD_CALLSTACK_SOURCES}
    ${LDPRELOAD_CALLSTACK_OS_SOURCES}
)



set(CMAKE_SHARED_LINKER_FLAGS "-Wl,--export-dynamic")

target_link_libraries (${LIBRARY_NAME}
        ${CMAKE_DL_LIBS}
    )
