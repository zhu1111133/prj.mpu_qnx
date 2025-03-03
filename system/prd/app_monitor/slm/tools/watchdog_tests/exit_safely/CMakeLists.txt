add_executable(exe_watchdog_test_exit
    main.cpp)

target_link_libraries(exe_watchdog_test_exit PRIVATE 
    exe_watchdog_test_common)

install(TARGETS exe_watchdog_test_exit DESTINATION usr/bin)