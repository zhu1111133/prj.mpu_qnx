setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${RUNTIME_MGR_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(CMN_LOG_STUBS_SOURCE_PATH ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging)
set(RUNTIME_MGR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip/runtime)
set(INTERNAL_PATH ${CMAKE_SOURCE_DIR}/libsomeip/include/internal)

# Set path of stubs
set(RUN_MGR_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/RuntimeManager_UT/Stubs)
set(RUN_MGR_THREAD_STUBS_PATH ${RUN_MGR_STUBS_PATH}/libsomeip/thread)

file(GLOB RUNTIME_MGR_UT_SOURCES *.cpp)
file(GLOB RUNTIME_MGR_SOURCES ${RUNTIME_MGR_SOURCE_PATH}/src/runtime_manager.cpp)
file(GLOB THREAD_STUB_SOURCE ${RUN_MGR_THREAD_STUBS_PATH}/src/*.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${RUNTIME_MGR_UT_SOURCES}
        ${RUNTIME_MGR_SOURCES}
        ${RUN_MGR_STUBS_PATH}/libsomeip/common/src/config_manager.cpp
        ${RUN_MGR_STUBS_PATH}/libsomeip/logging/src/log_manager.cpp
        ${RUN_MGR_STUBS_PATH}/libsomeip/message/src/message_impl.cpp
        ${RUN_MGR_STUBS_PATH}/libsomeip/runtime/src/runtime_application.cpp
        ${THREAD_STUB_SOURCE}
    INCLUDE_DIRS
        ${INTERNAL_PATH}
        ${CMN_LOG_STUBS_SOURCE_PATH}/include
        ${RUN_MGR_STUBS_PATH}/libsomeip/common/include
        ${RUN_MGR_STUBS_PATH}/libsomeip/message/include
        ${RUN_MGR_STUBS_PATH}/libsomeip/runtime/include
        ${RUN_MGR_THREAD_STUBS_PATH}/include
        ${RUNTIME_MGR_SOURCE_PATH}/include
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
