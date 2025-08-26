# //=============================================================================
# // C O P Y R I G H T
# //-----------------------------------------------------------------------------
# /// \copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
# //
# // The reproduction, distribution and utilization of this file as
# // well as the communication of its contents to others without express
# // authorization is prohibited. Offenders will be held liable for the
# // payment of damages. All rights reserved in the event of the grant
# // of a patent, utility model or design.
# //=============================================================================

set(LIBRARY_NAME "malloc_observer")

set(OBSERVER_SOURCES
    numberhelpers.c
    ldpreload.c
    mallocDb.c
    red_black_tree.c
    )

if (${CMAKE_SYSTEM_NAME} STREQUAL LINUX)
    set (OBSERVER_OS_SOURCES
        BacktraceLinux.c
    )
endif()

if (${CMAKE_SYSTEM_NAME} STREQUAL QNX)
    set (OBSERVER_OS_SOURCES
        BacktraceQnx.c 
    )
endif()

add_library(
    ${LIBRARY_NAME} SHARED
    ${OBSERVER_SOURCES}
    ${OBSERVER_OS_SOURCES}
)



set(CMAKE_SHARED_LINKER_FLAGS "-Wl,--export-dynamic")

target_link_libraries (${LIBRARY_NAME}
    Threads::Threads
    )
