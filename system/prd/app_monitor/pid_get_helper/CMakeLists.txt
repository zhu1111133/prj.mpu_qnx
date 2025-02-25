add_library(pid_get STATIC 
    get_pid/get_process_id.cpp
    get_pid/IPidCollector.cpp
    get_pid/PidGetHelper.cpp
    get_pid/FileOperationHelper.cpp)

target_link_libraries(pid_get PRIVATE PRD::LOG)

target_include_directories(pid_get PUBLIC 
    ./
    ${COMMON_DIR})

add_library(PRD::PID_GET ALIAS pid_get)