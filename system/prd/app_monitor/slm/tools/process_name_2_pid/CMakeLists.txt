################# prd_get_pid ####################
add_executable(prd_get_pid 
    translate_processname2pid.cpp)

target_include_directories(prd_get_pid PUBLIC 
     ${PRD_DIR}/get_pid/)

target_link_libraries(prd_get_pid PRD::PID_GET)
# used to test the get pid function through process full name(process name + arguments)
install(TARGETS prd_get_pid RUNTIME DESTINATION bin) 
####################################################