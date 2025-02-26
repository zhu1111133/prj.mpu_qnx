setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${SOMEIP_MAP_TYPES_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(SOMEIP_MAP_TYPES_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/routing)
set(SOMEIP_MAP_TYPES_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/SomeIpMapTypes_UT/Stubs)
set(THREAD_STUB_PATH ${SOMEIP_MAP_TYPES_STUBS_PATH}/libsomeip/thread)

file(GLOB SOMEIP_MAP_TYPES_UT_SOURCES *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${SOMEIP_MAP_TYPES_UT_SOURCES}
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include
        ${SOMEIP_MAP_TYPES_SOURCE_PATH}/include
        ${THREAD_STUB_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/include/internal
        ${CMAKE_SOURCE_DIR}/libsomeip/logging/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/common/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
