set(ERROR_REPORT_LIB error_report)

add_library(${ERROR_REPORT_LIB} STATIC
    src/${DRIVEOS_BUILD_TYPE}/EPLReporter.cpp
    src/ShutdownTrigger.cpp
    src/PowerManagerHelper.cpp)

target_include_directories(${ERROR_REPORT_LIB} PUBLIC
    ${STM_GENERIC_DIR}/pm/include)

target_include_directories(${ERROR_REPORT_LIB} PUBLIC
    include)

target_link_libraries(${ERROR_REPORT_LIB} PUBLIC
    STM::LOG
    STM::IPC
    STM::OS_INFRASTRUCTURE)

add_library(STM::ERROR_REPORT ALIAS ${ERROR_REPORT_LIB})
