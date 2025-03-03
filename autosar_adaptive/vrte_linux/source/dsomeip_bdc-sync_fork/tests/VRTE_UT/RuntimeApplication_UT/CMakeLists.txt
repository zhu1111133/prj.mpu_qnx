setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${RUNTIME_APP_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(RUNTIME_APP_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/runtime)
set(MSG_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/message)
set(INTERNAL_PATH ${CMAKE_SOURCE_DIR}/libsomeip/include/internal)
set(ROUTING_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/routing)

# Set path of stubs
set(CMN_STUBS_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/common/stubs)
set(LOGGING_STUBS_SOURCE_PATH ${CMN_STUBS_SOURCE_PATH}/libsomeip/logging)
set(RUN_APP_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/RuntimeApplication_UT/Stubs)
set(RUN_APP_ROUTING_STUBS_PATH ${RUN_APP_STUBS_PATH}/libsomeip/routing)
set(RUN_APP_COMMON_STUBS_PATH ${RUN_APP_STUBS_PATH}/libsomeip/common)
set(RUN_APP_RUNTIME_STUBS_PATH ${RUN_APP_STUBS_PATH}/libsomeip/runtime)
set(RUN_APP_LOGGING_STUBS_PATH ${RUN_APP_STUBS_PATH}/libsomeip/logging)
set(RUN_APP_THREAD_STUBS_PATH ${RUN_APP_STUBS_PATH}/libsomeip/thread)

file(GLOB RUNTIME_APP_UT_SOURCES *.cpp)
file(GLOB RUNTIME_APP_SOURCES ${RUNTIME_APP_SOURCE_PATH}/src/runtime_application.cpp)
file(GLOB RUNTIME_APP_STUB_SOURCES ${RUN_APP_COMMON_STUBS_PATH}/src/config_manager.cpp)
file(GLOB RUNTIME_APP_RUNTIME_STUB_SOURCES ${RUN_APP_RUNTIME_STUBS_PATH}/src/application_gateway.cpp)
file(GLOB RUNTIME_APP_LOGGING_STUB_SOURCES ${RUN_APP_LOGGING_STUBS_PATH}/src/log_manager.cpp)
file(GLOB THREAD_STUB_SOURCE ${RUN_APP_THREAD_STUBS_PATH}/src/*.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${RUNTIME_APP_UT_SOURCES}
        ${RUNTIME_APP_SOURCES}
        ${THREAD_STUB_SOURCE}
        ${MSG_SOURCE_PATH}/src/message_impl.cpp
        ${MSG_SOURCE_PATH}/src/vector_converter_impl.cpp
        ${RUN_APP_STUBS_PATH}/libsomeip_sd/runtime/src/sd_runtime.cpp
        ${RUNTIME_APP_STUB_SOURCES}
        ${RUNTIME_APP_RUNTIME_STUB_SOURCES}
        ${RUNTIME_APP_LOGGING_STUB_SOURCES}
    INCLUDE_DIRS
        ${CMN_STUBS_SOURCE_PATH}
        ${RUN_APP_THREAD_STUBS_PATH}/include
        ${RUN_APP_STUBS_PATH}/libsomeip_sd/include
        ${RUN_APP_RUNTIME_STUBS_PATH}/include
        ${RUN_APP_COMMON_STUBS_PATH}/include
        ${RUN_APP_ROUTING_STUBS_PATH}/include
        ${RUNTIME_APP_SOURCE_PATH}/include
        ${MSG_SOURCE_PATH}/include
        ${INTERNAL_PATH}
        ${ROUTING_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${LOGGING_STUBS_SOURCE_PATH}/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
