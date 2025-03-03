setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${SOMEIP_MAP_HNDLR_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(SOMEIP_MAP_HNDLR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/routing)
set(SOMEIP_MAP_HANDLER_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/SomeIpMapHandler_UT/Stubs)
file(GLOB SOMEIP_MAP_HNDLR_MSG_STUBS ${SOMEIP_MAP_HANDLER_STUBS_PATH}/libsomeip/message/src/*.cpp)
file(GLOB SOMEIP_MAP_HNDLR_SOURCE ${SOMEIP_MAP_HNDLR_SOURCE_PATH}/src/someip_map_handler.cpp)
file(GLOB SOMEIP_MAP_HNDLR_UT_SOURCES *.cpp)


add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${SOMEIP_MAP_HNDLR_UT_SOURCES}
        ${SOMEIP_MAP_HNDLR_SOURCE}
        ${SOMEIP_MAP_HNDLR_MSG_STUBS}
    INCLUDE_DIRS
        ${SOMEIP_MAP_HANDLER_STUBS_PATH}/libsomeip/message/include/
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${SOMEIP_MAP_HNDLR_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/include/internal/
        ${CMAKE_SOURCE_DIR}/libsomeip/logging/include/
        ${SOMEIP_MAP_HANDLER_STUBS_PATH}/libsomeip/thread/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/routing/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
