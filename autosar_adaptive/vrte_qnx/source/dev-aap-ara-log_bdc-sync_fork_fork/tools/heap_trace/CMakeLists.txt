# //=============================================================================
# // C O P Y R I G H T
# //-----------------------------------------------------------------------------
# /// \copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
# //
# // The reproduction, distribution and utilization of this file as
# // well as the communication of its contents to others without express
# // authorization is prohibited. Offenders will be held liable for the
# // payment of damages. All rights reserved in the event of the grant
# // of a patent, utility model or design.
# //=============================================================================

set(HEAP_TRACE "heap_trace")

set(HEAP_TRACE_SOURCES
    ldpreload.c
    backtrace.c
)

set(HEAP_TRACE_CTRL_SOURCES
    tracer.cpp
)

if (${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    set (HEAP_TRACE_OS_SOURCES
        backtrace_linux.c
    )
endif()

if (${CMAKE_SYSTEM_NAME} STREQUAL "QNX")
    set (HEAP_TRACE_OS_SOURCES
        backtrace_qnx.c
    )
endif()

set(CMAKE_SHARED_LINKER_FLAGS "-Wl,--export-dynamic")

add_library(${HEAP_TRACE} SHARED
    ${HEAP_TRACE_OS_SOURCES}
    ${HEAP_TRACE_SOURCES}
)

add_library(${HEAP_TRACE_CTRL_TARGET} SHARED
    ${HEAP_TRACE_CTRL_SOURCES}
)
 
add_dependencies(build_BT ${HEAP_TRACE})
add_dependencies(build_BT ${HEAP_TRACE_CTRL_TARGET})

target_link_libraries(${HEAP_TRACE} ${CMAKE_DL_LIBS} ${CMAKE_THREAD_LIBS_INIT})
target_link_libraries(${HEAP_TRACE_CTRL_TARGET} ${CMAKE_DL_LIBS} ${CMAKE_THREAD_LIBS_INIT})

install(
    TARGETS             ${HEAP_TRACE} ${HEAP_TRACE_CTRL_TARGET}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    OPTIONAL
)
