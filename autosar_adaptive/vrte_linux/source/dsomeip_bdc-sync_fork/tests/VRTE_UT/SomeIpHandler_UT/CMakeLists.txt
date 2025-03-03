setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${SOMEIP_HANDLER_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(CMN_STUBS_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/common/stubs)
set(SOMEIP_HANDLER_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/routing)
set(SOMEIP_HANDLER_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/SomeIpHandler_UT/Stubs)
set(SOMEIP_HANDLER_COMMUNICATOR_STUBS_PATH ${SOMEIP_HANDLER_STUBS_PATH}/libsomeip/communicator)
set(SOMEIP_HANDLER_ROUTING_STUBS_PATH ${SOMEIP_HANDLER_STUBS_PATH}/libsomeip/routing)
set(SOMEIP_HANDLER_COMMON_STUBS_PATH ${SOMEIP_HANDLER_STUBS_PATH}/libsomeip/common)
set(SOMEIP_HANDLER_THREAD_STUBS_PATH ${SOMEIP_HANDLER_STUBS_PATH}/libsomeip/thread)
set(MESSAGE_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/message)

file(GLOB SOMEIP_HANDLER_UT_SOURCES *.cpp)
file(GLOB SOMEIP_HANDLER_COMMUNICATOR_STUBS_SOURCES ${SOMEIP_HANDLER_COMMUNICATOR_STUBS_PATH}/src/*.cpp)
file(GLOB SOMEIP_HANDLER_ROUTING_STUBS_SOURCES ${SOMEIP_HANDLER_ROUTING_STUBS_PATH}/src/*.cpp)
file(GLOB SOMEIP_HANDLER_SOURCES ${SOMEIP_HANDLER_SOURCE_PATH}/src/someip_handler.cpp)
file(GLOB THREAD_STUB_SOURCE ${SOMEIP_HANDLER_THREAD_STUBS_PATH}/src/*.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${SOMEIP_HANDLER_UT_SOURCES}
        ${SOMEIP_HANDLER_SOURCES}
        ${SOMEIP_HANDLER_COMMUNICATOR_STUBS_SOURCES}
        ${SOMEIP_HANDLER_ROUTING_STUBS_SOURCES}
        ${SOMEIP_HANDLER_COMMON_STUBS_PATH}/src/config_reader.cpp
        ${THREAD_STUB_SOURCE}
        ${MESSAGE_SOURCE_PATH}/src/message_impl.cpp
        ${MESSAGE_SOURCE_PATH}/src/vector_converter_impl.cpp
    INCLUDE_DIRS
        ${CMN_STUBS_SOURCE_PATH}/libsomeip/logging/include
        ${SOMEIP_HANDLER_THREAD_STUBS_PATH}/include
        ${SOMEIP_HANDLER_SOURCE_PATH}/include
        ${SOMEIP_HANDLER_COMMUNICATOR_STUBS_PATH}/include
        ${SOMEIP_HANDLER_ROUTING_STUBS_PATH}/include
        ${SOMEIP_HANDLER_COMMON_STUBS_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/message/include
        ${MESSAGE_SOURCE_PATH}/include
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
