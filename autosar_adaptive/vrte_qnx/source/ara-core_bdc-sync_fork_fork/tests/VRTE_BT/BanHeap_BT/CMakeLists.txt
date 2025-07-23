# ===========================================================================
# C O P Y R I G H T
# ---------------------------------------------------------------------------
# (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the
# communication of its contents to others without express authorization is
# prohibited. Offenders will be held liable for the payment of damages. All
# rights reserved in the event of the grant of a patent, utility model or
# design.
# ===========================================================================

file(RELATIVE_PATH BT_NAME ${CMAKE_SOURCE_DIR}/tests/VRTE_BT ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(${BT_NAME} ${BT_NAME}.cpp)

target_include_directories(${BT_NAME}
    PRIVATE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/common>
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/tests/heap>
)

target_compile_options(${BT_NAME}
    PRIVATE
        "-std=c++17"
)

# Starting from GCC10, -fallocation-dce is enabled by default, which causes the test to fail
# due to the fact that only simple allocations/deallocations are tested, which can be optimized away.
# See #69242
if(CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL 10)
    target_compile_options(${BT_NAME}
    PRIVATE 
    "-fno-allocation-dce"
    )
endif()

target_link_libraries(${BT_NAME}
    ara::core
    GTest::gmock_main
    ${BAN_HEAP_TARGET}
)

install(TARGETS ${BT_NAME}
        RUNTIME
        DESTINATION share/test/VRTE_BT/${package_name}
        COMPONENT BT
)
