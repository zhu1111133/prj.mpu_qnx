################# prd_test_crash_first_time ####################
add_executable(prd_test_crash_first_time 
    prd_test_crash_first_time.cpp)

install(TARGETS prd_test_crash_first_time RUNTIME DESTINATION bin) 
####################################################

################# prd_test_running_manually ####################
add_executable(prd_test_running_manually 
    prd_test_running_manually.cpp)

install(TARGETS prd_test_running_manually RUNTIME DESTINATION bin)

################# prd_test_crash_immediately ####################
add_executable(prd_test_crash_immediately 
    prd_test_crash_immediately.cpp)

install(TARGETS prd_test_crash_immediately RUNTIME DESTINATION bin) 
####################################################


