setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${OPTION_IMPL_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(OPTION_IMPL_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip_sd/message)
set(OPTION_IMPL_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/OptionImpl_UT/Stubs/libsomeip_sd/message)
set(MESSAGE_IMPL_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/OptionImpl_UT/Stubs/libsomeip/message)

file(GLOB OPTION_IMPL_UT_SOURCES *.cpp)
file(GLOB OPTION_IMPL_SOURCES ${OPTION_IMPL_SOURCE_PATH}/src/option_impl.cpp)
file(GLOB OPTION_IMPL_STUB_SOURCES ${OPTION_IMPL_STUB_SOURCE_PATH}/src/*.cpp)
file(GLOB MESSAGE_IMPL_STUB_SOURCES ${MESSAGE_IMPL_STUB_SOURCE_PATH}/src/*.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${OPTION_IMPL_UT_SOURCES}
        ${OPTION_IMPL_SOURCES}
        ${OPTION_IMPL_STUB_SOURCES}
        ${MESSAGE_IMPL_STUB_SOURCES}
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${OPTION_IMPL_SOURCE_PATH}/include
        ${OPTION_IMPL_STUB_SOURCE_PATH}/include
        ${MESSAGE_IMPL_STUB_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/logging/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/common/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
