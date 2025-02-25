add_library(exe_watchdog_test_common 
    log/log.cpp)

target_include_directories(exe_watchdog_test_common PUBLIC 
    ./
    ./include)

target_link_libraries(exe_watchdog_test_common PUBLIC 
    PRD::GENERIC_LOG
    PRD::FDBUS)

add_subdirectory(forever_run_with_sigint)
add_subdirectory(exit_safely)