setup_unit_test_base()

if (${do_Coverage} STREQUAL "gcov")
  message ("-- ${THIS_TEST_NAME}: generate test coverage")
  append_coverage_compiler_flags()
  setup_target_for_coverage(
    NAME ${THIS_TEST_NAME}_coverage
    EXECUTABLE ${CMAKE_CURRENT_BINARY_DIR}/${THIS_TEST_NAME} ${SD_MNGR_GTEST_RUNTIME_ARGS}
    EXCLUDE "/usr/include/*"
            "$ENV{SDK_PATH}/*"
    )
endif(${do_Coverage} STREQUAL "gcov")

set(SD_MNGR_SOURCE_PATH ${CMAKE_SOURCE_DIR}/libsomeip_sd)
set(SD_MNGR_STUBS_PATH ${CMAKE_SOURCE_DIR}/tests/VRTE_UT/SDManager_UT/Stubs)
set(SD_MNGR_THREAD_STUBS_PATH ${SD_MNGR_STUBS_PATH}/libsomeip/thread)

file(GLOB THREAD_STUB_SOURCE ${SD_MNGR_THREAD_STUBS_PATH}/src/*.cpp)
file(GLOB SD_MNGR_SOURCE ${SD_MNGR_SOURCE_PATH}/src/service_discovery_manager.cpp)
file(GLOB SD_MNGR_UT_SOURCES *.cpp)

add_vrte_ut(${THIS_TEST_NAME}
    SOURCES_CPP
        ${SD_MNGR_UT_SOURCES}
        ${SD_MNGR_SOURCE}
        ${SD_MNGR_STUBS_PATH}/libsomeip/common/src/config_manager.cpp
        ${SD_MNGR_STUBS_PATH}/libsomeip/communicator/src/udp_handler.cpp
        ${SD_MNGR_STUBS_PATH}/libsomeip/message/src/message_impl.cpp
        ${SD_MNGR_STUBS_PATH}/libsomeip_sd/message/src/message_sd_impl.cpp
        ${THREAD_STUB_SOURCE}
    INCLUDE_DIRS
        ${CMAKE_SOURCE_DIR}/tests/common/stubs/libsomeip/logging/include/
        ${SD_MNGR_STUBS_PATH}/libsomeip/common/include/
        ${SD_MNGR_STUBS_PATH}/libsomeip/communicator/include/
        ${SD_MNGR_STUBS_PATH}/libsomeip/message/include/
        ${SD_MNGR_THREAD_STUBS_PATH}/include/
        ${SD_MNGR_STUBS_PATH}/libsomeip_sd/routing/include/
        ${SD_MNGR_STUBS_PATH}/libsomeip_sd/message/include/
        ${SD_MNGR_STUBS_PATH}/libsomeip_sd/service_discovery/include/
        ${SD_MNGR_SOURCE_PATH}/include/internal
        ${CMAKE_SOURCE_DIR}/libsomeip/common/include/
        ${CMAKE_SOURCE_DIR}/libsomeip/include/
        ${CMAKE_SOURCE_DIR}/libsomeip_sd/service_discovery/include/
)

target_compile_definitions(${THIS_TEST_NAME} PRIVATE
    -DUNIT_TEST
)
target_compile_options(${THIS_TEST_NAME} PRIVATE 
    -Wno-unused-variable -Wno-unused-function -Wno-error -Wno-unused-parameter
)
