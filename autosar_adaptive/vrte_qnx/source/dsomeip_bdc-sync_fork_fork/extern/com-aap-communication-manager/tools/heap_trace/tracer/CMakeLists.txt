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

set(HEAP_TRACER "heap_tracer")

add_library(${HEAP_TRACER} STATIC
    tracer.cpp)

target_include_directories(${HEAP_TRACER} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR})
    
install(
    TARGETS             ${HEAP_TRACER}
    LIBRARY DESTINATION lib
    OPTIONAL)
