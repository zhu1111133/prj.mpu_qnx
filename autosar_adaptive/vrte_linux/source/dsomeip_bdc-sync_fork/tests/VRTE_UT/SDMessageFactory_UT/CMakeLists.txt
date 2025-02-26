setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${SD_MESSAGE_FACTORY_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(SD_MESSAGE_FACTORY_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip_sd/service_discovery)
set(SD_MESSAGE_FACTORY_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/SDMessageFactory_UT/Stubs)

file(GLOB SD_MESSAGE_FACTORY_UT_SOURCES *.cpp)
file(GLOB SD_MESSAGE_FACTORY_SOURCES ${SD_MESSAGE_FACTORY_SOURCE_PATH}/src/sd_message_factory.cpp)
file(GLOB MESSAGE_SD_IMPL_STUB_SOURCES ${SD_MESSAGE_FACTORY_STUB_SOURCE_PATH}/libsomeip_sd/message/src/*.cpp)
file(GLOB MESSAGE_IMPL_STUB_SOURCES ${SD_MESSAGE_FACTORY_STUB_SOURCE_PATH}/libsomeip/message/src/*.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${SD_MESSAGE_FACTORY_UT_SOURCES}
        ${SD_MESSAGE_FACTORY_SOURCES}
        ${MESSAGE_SD_IMPL_STUB_SOURCES}
        ${MESSAGE_IMPL_STUB_SOURCES}
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${SD_MESSAGE_FACTORY_SOURCE_PATH}/include/
        ${SD_MESSAGE_FACTORY_STUB_SOURCE_PATH}/libsomeip_sd/message/include/
        ${SD_MESSAGE_FACTORY_STUB_SOURCE_PATH}/libsomeip/message/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/common/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
