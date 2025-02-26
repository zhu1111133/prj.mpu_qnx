setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${SD_RUNTIME_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(CMN_STUBS_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/common/stubs)
set(LOG_STUBS_SOURCE_PATH ${CMN_STUBS_SOURCE_PATH}/libsomeip/logging)
set(SD_RUNTIME_STUBS_PATH ${CMAKE_CURRENT_SOURCE_DIR}/Stubs/)
set(SD_RUNTIME_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip_sd/runtime)

file(GLOB SD_RUNTIME_UT_SOURCES *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${SD_RUNTIME_UT_SOURCES}
        ${SD_RUNTIME_STUBS_PATH}/libsomeip/logging/src/log_manager.cpp
        ${SD_RUNTIME_STUBS_PATH}/libsomeip_sd/src/service_discovery_manager.cpp
        ${SD_RUNTIME_STUBS_PATH}/libsomeip_sd/runtime/src/local_gateway.cpp
    INCLUDE_DIRS
        ${SD_RUNTIME_STUBS_PATH}/libsomeip_sd/include/internal
        ${SD_RUNTIME_STUBS_PATH}/libsomeip_sd/runtime/include
        ${SD_RUNTIME_SOURCE_PATH}/include
        ${SD_RUNTIME_SOURCE_PATH}/src
        ${CMAKE_SOURCE_DIR}/libsomeip/include
        ${CMAKE_SOURCE_DIR}/libsomeip_sd/include
        ${LOG_STUBS_SOURCE_PATH}/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
