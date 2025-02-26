setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${SD_MAP_HNDLR_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(CMN_STUBS_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/common/stubs)
set(SD_MAP_HNDLR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip_sd/routing)
set(SD_MAP_HNDLR_STUB_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/SDMapHandler_UT/Stubs)
set(SD_MAP_HNDLR_THREAD_STUBS_PATH ${SD_MAP_HNDLR_STUB_SOURCE_PATH}/libsomeip/thread)

file(GLOB THREAD_STUB_SOURCE ${SD_MAP_HNDLR_THREAD_STUBS_PATH}/src/*.cpp)
file(GLOB SD_MAP_HNDLR_SOURCE ${SD_MAP_HNDLR_SOURCE_PATH}/src/sd_map_handler.cpp)
file(GLOB SD_MAP_HNDLR_UT_SOURCES *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
    	${SD_MAP_HNDLR_UT_SOURCES}
        ${SD_MAP_HNDLR_SOURCE}
        ${THREAD_STUB_SOURCE}
    INCLUDE_DIRS
        ${CMN_STUBS_SOURCE_PATH}/libsomeip/logging/include/
        ${SD_MAP_HNDLR_THREAD_STUBS_PATH}/include/
        ${SD_MAP_HNDLR_STUB_SOURCE_PATH}/libsomeip_sd/message/include/
        ${SD_MAP_HNDLR_STUB_SOURCE_PATH}/libsomeip_sd/service_discovery/include/
        ${SD_MAP_HNDLR_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/logging/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/common/include/
        ${CMAKE_SOURCE_DIR}/libsomeip_sd/message/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
