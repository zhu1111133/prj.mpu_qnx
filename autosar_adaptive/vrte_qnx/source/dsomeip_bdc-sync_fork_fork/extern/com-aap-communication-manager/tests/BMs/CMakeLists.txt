link_libraries(iox_ac3log_adapter)

set(CURRENT_TEST_TYPE "BM")

# Name of test-runner application
set(GTEST_EXE "_benchmark")

add_custom_target(${CURRENT_TEST_TYPE}s)

set(BM_IPC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/BM_IPC)

add_subdirectory(BM_IPC)
add_subdirectory(BM_Someip_Tcp)
add_subdirectory(BM_Someip_Udp)

add_subdirectory(utils)
