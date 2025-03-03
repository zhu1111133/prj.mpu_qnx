link_libraries(iox_ac3log_adapter)

set(CURRENT_TEST_TYPE "BMs")

# Name of test-runner application
set(MAIN_TEST_EXE "_main_test_exe")

add_custom_target(${CURRENT_TEST_TYPE})

set(BM_IPC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/BM_IPC)

add_subdirectory(BM_IPC)
add_subdirectory(BM_Someip_Tcp)
add_subdirectory(BM_Someip_Udp)

add_subdirectory(utils)