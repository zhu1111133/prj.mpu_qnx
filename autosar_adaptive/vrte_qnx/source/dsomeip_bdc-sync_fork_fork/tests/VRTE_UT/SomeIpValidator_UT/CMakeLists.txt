setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${CONFIG_MANAGER_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(SOMEIP_VALIDATOR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/routing)
set(SOMEIP_VALIDATOR_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/SomeIpValidator_UT/Stubs)
set(THREAD_STUB_PATH ${SOMEIP_VALIDATOR_STUBS_PATH}/libsomeip/thread)

file(GLOB SOMEIP_VALIDATOR_UT_SOURCES *.cpp)
file(GLOB SOMEIP_VALIDATOR_SOURCES ${SOMEIP_VALIDATOR_SOURCE_PATH}/src/someip_validator.cpp)
file(GLOB SOMEIP_CONFIG_MNGR_STUB_SOURCES ${SOMEIP_VALIDATOR_STUBS_PATH}/libsomeip/common/src/config_manager.cpp)
file(GLOB SOMEIP_MAP_HANDLER_STUB_SOURCES ${SOMEIP_VALIDATOR_STUBS_PATH}/libsomeip/routing/src/someip_map_handler.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${SOMEIP_VALIDATOR_UT_SOURCES}
        ${SOMEIP_VALIDATOR_SOURCES}
        ${SOMEIP_CONFIG_MNGR_STUB_SOURCES}
        ${SOMEIP_MAP_HANDLER_STUB_SOURCES}
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include
        ${SOMEIP_VALIDATOR_STUBS_PATH}/libsomeip/common/include
        ${SOMEIP_VALIDATOR_STUBS_PATH}/libsomeip/routing/include
        ${SOMEIP_VALIDATOR_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/message/include
        ${CMAKE_SOURCE_DIR}/libsomeip/communicator/include
        ${THREAD_STUB_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/include/internal/
        ${CMAKE_SOURCE_DIR}/libsomeip/logging/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/common/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
