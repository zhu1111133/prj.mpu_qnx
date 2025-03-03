setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${LOCAL_GW_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(LOCAL_GW_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip_sd/runtime)
set(LOCAL_GW_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/LocalGateway_UT/Stubs)

file(GLOB LOCAL_GW_UT_SOURCES *.cpp)
file(GLOB LOCAL_GW_SOURCES ${LOCAL_GW_SOURCE_PATH}/src/local_gateway.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${LOCAL_GW_STUBS_PATH}/libsomeip_sd/src/service_discovery_manager.cpp
        ${LOCAL_GW_UT_SOURCES}
        ${LOCAL_GW_SOURCES}
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include
        ${LOCAL_GW_SOURCE_PATH}/include
        ${LOCAL_GW_STUBS_PATH}/libsomeip_sd/include
        ${LOCAL_GW_STUBS_PATH}/libsomeip_sd/include/internal
        ${LOCAL_GW_STUBS_PATH}/libsomeip_sd/message/include
        ${LOCAL_GW_STUBS_PATH}/libsomeip_sd/routing/include
        ${LOCAL_GW_STUBS_PATH}/libsomeip_sd/service_discovery/include
        ${LOCAL_GW_STUBS_PATH}/libsomeip/common/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
