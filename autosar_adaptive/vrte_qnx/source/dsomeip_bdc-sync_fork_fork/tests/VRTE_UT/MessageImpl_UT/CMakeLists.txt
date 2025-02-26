setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${MESSAGE_IMPL_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")


set(MESSAGE_IMPL_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/message)

# Set path of stubs
set(MESSAGE_IMPL_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/MessageImpl_UT/Stubs)
set(MESSAGE_IMPL_ARALOG_STUBS_PATH ${MESSAGE_IMPL_STUBS_PATH}/ara/log)
set(MESSAGE_IMPL_LOGGING_STUBS_PATH ${MESSAGE_IMPL_STUBS_PATH}/libsomeip/logging)
set(MESSAGE_IMPL_MSG_STUBS_PATH ${MESSAGE_IMPL_STUBS_PATH}/libsomeip/message)

file(GLOB_RECURSE MESSAGE_IMPL_SOURCES ${MESSAGE_IMPL_SOURCE_PATH}/src/message_impl.cpp)
file(GLOB MESSAGE_IMPL_UT_SOURCES *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${MESSAGE_IMPL_UT_SOURCES}
        ${MESSAGE_IMPL_SOURCES}
    INCLUDE_DIRS
        ${MESSAGE_IMPL_ARALOG_STUBS_PATH}
        ${MESSAGE_IMPL_LOGGING_STUBS_PATH}/include
        ${MESSAGE_IMPL_MSG_STUBS_PATH}/include
        ${MESSAGE_IMPL_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/logging/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
