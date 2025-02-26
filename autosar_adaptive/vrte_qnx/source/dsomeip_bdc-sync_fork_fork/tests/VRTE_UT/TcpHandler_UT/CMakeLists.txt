setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${TCP_HANDLER_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(COMMON_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/TcpHandler_UT/Stubs/libsomeip/common)
set(COMM_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/TcpHandler_UT/Stubs/libsomeip/communicator)
set(MSG_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/TcpHandler_UT/Stubs/libsomeip/message)
set(THREAD_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/TcpHandler_UT/Stubs/libsomeip/thread)

set(COMM_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/communicator)

file(GLOB_RECURSE TCP_HANDLER_SOURCE ${COMM_SOURCE_PATH}/src/tcp_handler.cpp)
file(GLOB COMM_STUB_SOURCES ${COMM_STUB_SOURCE_PATH}/src/*.cpp)
file(GLOB MSG_STUB_SOURCES ${MSG_STUB_SOURCE_PATH}/src/*.cpp)
file(GLOB THREAD_STUB_SOURCES ${THREAD_STUB_SOURCE_PATH}/src/*.cpp)
file(GLOB_RECURSE SOCKET_STUB_SOURCE ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/TcpHandler_UT/Stubs/sys/socket.cpp)
file(GLOB COMM_UT_SOURCES *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${COMM_STUB_SOURCES}
        ${COMM_UT_SOURCES}
        ${COMMON_STUB_SOURCE_PATH}/src/config_manager.cpp
        ${MSG_STUB_SOURCES}
        ${THREAD_STUB_SOURCES}
        ${SOCKET_STUB_SOURCE}
        ${TCP_HANDLER_SOURCE}
    INCLUDE_DIRS
        ${COMM_STUB_SOURCE_PATH}/include
        ${COMMON_STUB_SOURCE_PATH}/include
        ${THREAD_STUB_SOURCE_PATH}/include
        ${MSG_STUB_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/common/include/
        ${COMM_SOURCE_PATH}/include
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
