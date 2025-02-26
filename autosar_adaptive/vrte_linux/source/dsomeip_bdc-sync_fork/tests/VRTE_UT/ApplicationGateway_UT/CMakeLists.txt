setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${APP_GATEWAY_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(APP_GATEWAY_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/runtime)
set(INTERNAL_PATH ${CMAKE_SOURCE_DIR}/libsomeip/include/internal)

# Set path of stubs
set(CMN_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/common/stubs)
set(CMN_LOGGING_STUBS_PATH ${CMN_STUBS_PATH}/libsomeip/logging)
set(APP_GW_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/ApplicationGateway_UT/Stubs)
set(APP_GW_ROUTING_STUBS_PATH ${APP_GW_STUBS_PATH}/libsomeip/routing)
set(APP_GW_COMMON_STUBS_PATH ${APP_GW_STUBS_PATH}/libsomeip/common)
set(APP_GW_MSG_STUBS_PATH ${APP_GW_STUBS_PATH}/libsomeip/message)
set(APP_GW_THREAD_STUBS_PATH ${APP_GW_STUBS_PATH}/libsomeip/thread)
set(APP_GW_SD_RUNTIME_STUBS_PATH ${APP_GW_STUBS_PATH}/libsomeip_sd/runtime)

file(GLOB APP_GATEWAY_UT_SOURCES *.cpp)
file(GLOB APP_GATEWAY_SOURCES ${APP_GATEWAY_SOURCE_PATH}/src/application_gateway.cpp)
file(GLOB APP_GATEWAY_STUB_SOURCES ${APP_GW_COMMON_STUBS_PATH}/src/config_manager.cpp)
file(GLOB APP_GATEWAY_ROUTING_STUB_SOURCES ${APP_GW_ROUTING_STUBS_PATH}/src/someip_handler.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${APP_GATEWAY_UT_SOURCES}
        ${APP_GATEWAY_SOURCES}
        ${APP_GW_THREAD_STUBS_PATH}/src/thread_pool.cpp
        ${APP_GW_THREAD_STUBS_PATH}/src/thread_impl.cpp
        ${APP_GW_MSG_STUBS_PATH}/src/message_impl.cpp
        ${APP_GW_MSG_STUBS_PATH}/src/vector_converter_impl.cpp
        ${APP_GW_SD_RUNTIME_STUBS_PATH}/src/sd_runtime.cpp
        ${APP_GATEWAY_STUB_SOURCES}
        ${APP_GATEWAY_ROUTING_STUB_SOURCES}
        ${APP_GW_ROUTING_STUBS_PATH}/src/someip_map_handler.cpp
    INCLUDE_DIRS
        ${APP_GW_STUBS_PATH}
        ${CMN_STUBS_PATH}
        ${APP_GW_COMMON_STUBS_PATH}/include
        ${APP_GW_ROUTING_STUBS_PATH}/include
        ${APP_GW_STUBS_PATH}/libsomeip_sd/include
        ${APP_GATEWAY_SOURCE_PATH}/include
        ${APP_GW_MSG_STUBS_PATH}/include
        ${APP_GW_THREAD_STUBS_PATH}/include
        ${APP_GW_ROUTING_STUBS_PATH}/include
        ${INTERNAL_PATH}
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
	    ${CMAKE_SOURCE_DIR}/libsomeip/common/include/
        ${CMN_LOGGING_STUBS_PATH}/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
