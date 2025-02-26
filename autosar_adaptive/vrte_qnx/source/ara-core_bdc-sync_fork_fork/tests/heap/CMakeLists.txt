# ===========================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------
# (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the
# communication of its contents to others without express authorization is
# prohibited. Offenders will be held liable for the payment of damages. All
# rights reserved in the event of the grant of a patent, utility model or
# design.
# ===========================================================================

set(CMAKE_SHARED_LINKER_FLAGS "-Wl,--export-dynamic")

# ban_heap
add_library(${BAN_HEAP_TARGET} SHARED ban_heap.cpp)

target_compile_options(${BAN_HEAP_TARGET} PRIVATE "-std=c++17")

target_link_libraries(${BAN_HEAP_TARGET} ara::core ${CMAKE_DL_LIBS}
                      ${CMAKE_THREAD_LIBS_INIT})

install(TARGETS ${BAN_HEAP_TARGET}
        LIBRARY DESTINATION share/test/lib/${package_name} COMPONENT BT)

install(TARGETS ${BAN_HEAP_TARGET}
        LIBRARY DESTINATION share/test/lib/${package_name} COMPONENT CT)
