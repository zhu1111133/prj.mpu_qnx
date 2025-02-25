if ("${TARGET}" STREQUAL "QNX")
    add_library (pm_qnx
        src/qnx/ProcessManager.cpp
        src/ProcessLimitDriver.cpp)

    add_library (PRD::PM_IMPL ALIAS pm_qnx)

    target_link_libraries(pm_qnx PRD::PM_BASE)

    target_include_directories(pm_qnx PUBLIC  ./inc/)
    target_include_directories(pm_qnx PRIVATE ./src/)
else()
    message(STATUS "target system: ${TARGET}")
    add_library(pm_qnx
        src/linux/ProcessManager.cpp
        src/ProcessLimitDriver.cpp)

    add_library(PRD::PM_IMPL ALIAS pm_qnx)

    target_link_libraries(pm_qnx PRD::PM_BASE)

    target_include_directories(pm_qnx PUBLIC  ./inc/)
    target_include_directories(pm_qnx PRIVATE ./src/)

endif()
