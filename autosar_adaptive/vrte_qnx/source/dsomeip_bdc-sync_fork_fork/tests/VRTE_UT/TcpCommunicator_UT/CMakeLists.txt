setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${TCP_COMMUNICATOR_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(TCP_COMMUNICATOR_STUBS ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/TcpCommunicator_UT/Stubs)
set(COMM_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/communicator)

file(GLOB_RECURSE TCP_COMMUNICATOR_SOURCE ${COMM_SOURCE_PATH}/src/tcp_communicator.cpp)
file(GLOB COMM_UT_SOURCES *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${COMM_UT_SOURCES}
        ${TCP_COMMUNICATOR_SOURCE}
        ${TCP_COMMUNICATOR_STUBS}/sys/socket.cpp
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${COMM_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/common/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
