add_library (pm_base
    src/ProcessManagerBase.cpp
    src/ExecInfo.cpp
    src/StateReporter.cpp)

add_library (PRD::PM_BASE ALIAS pm_base)

target_link_libraries(pm_base 
    PRD::FDS
    PRD::FDBUS
    PRD::SYSMON)

target_include_directories(pm_base PUBLIC  ./inc/)
target_include_directories(pm_base PRIVATE ./src/)
