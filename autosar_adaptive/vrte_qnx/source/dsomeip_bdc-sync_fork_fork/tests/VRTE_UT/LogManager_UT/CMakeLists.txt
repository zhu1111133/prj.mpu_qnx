setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${LOG_MANAGER_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(LOG_MGR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/logging)
set(COMMON_MGR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/common)

set(LOG_MGR_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/LogManager_UT/Stubs)

file(GLOB LOG_MGR_UT_SOURCES *.cpp)
file(GLOB LOG_MGR_STUB_SOURCES ${LOG_MGR_STUBS_PATH}/ara/log/logger.cpp)
file(GLOB LOG_MGR_SOURCES ${LOG_MGR_SOURCE_PATH}/src/log_manager.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${LOG_MGR_UT_SOURCES}
        ${LOG_MGR_SOURCES}
        ${LOG_MGR_STUB_SOURCES}
    INCLUDE_DIRS
        ${LOG_MGR_SOURCE_PATH}/include
        ${COMMON_MGR_SOURCE_PATH}/include
        ${LOG_MGR_STUBS_PATH}
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
