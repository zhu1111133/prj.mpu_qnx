add_executable(exe_watchdog_test
    main.cpp)

target_link_libraries(exe_watchdog_test PRIVATE 
    exe_watchdog_test_common)

install(TARGETS exe_watchdog_test DESTINATION usr/bin)