add_library (sysmon
    src/Component.cpp
    src/SysMonitor.cpp
    src/PidTracer.cpp
    src/PidCollector.cpp)

add_library (PRD::SYSMON ALIAS sysmon)

target_link_libraries(sysmon 
    PRD::FDS
    PRD::LAUNCHER
    PRD::LCM_CLIENT
    PRD::SHUTDOWN_HANDLER
    PRD::PID_GET)

target_include_directories(sysmon PUBLIC  
    ./inc/
    ${PRD_DIR})

target_include_directories(sysmon PRIVATE 
    ./src/
    ${EXM_DIR}/src/lcm_client/inc
    ${PRD_DIR}/get_pid/)
