set(USE_VXLOG           OFF             CACHE BOOL "Log to vxlog")
# available values as below:
#     - ALL_FUNCTION        default one
#     - LAUNCH_FUNCTION     only launch processes registered to exmd
#     - MONITOR_FUNCTION    only do monitor processes registered to exmd
set(USE_EXM_WORK_MODE   "ALL_FUNCTION"  CACHE STRING "Choose what work mode exmd will enter into")

set(USE_STR_MODE        ON              CACHE BOOL "Enable STR mode")

# available values as below:
#     - FDBUS               use fdbus com to receive lcm notification (shutdown/suspend/resume)
#     - SIGNAL              use SIGTERM(15) to receive lcm notification (shutdown)
set(USE_COM_MODE        "FDBUS"         CACHE STRING "fdbus communication with protobuf to receive shutdown notification")

# available values as below:
#     - XML                 use xml format to be parsed
#     - FLATBUFFERS         use flatbuffers format to be parsed
set(USE_PARSER_FORMAT   "XML"           CACHE STRING "which format is going to be parsed in runtime")

set(PRD_EXE_NAME        "rb-exmd"       CACHE STRING "Choose the name of prd module for executable")

add_definitions(-DPRD_EXE_NAME="${PRD_EXE_NAME}")

if (USE_STR_MODE)
    print_variable(USE_STR_MODE)
    add_definitions(-DSTR_MODE_ENABLED)
endif()

print_variable(USE_COM_MODE)

print_variable(USE_EXM_WORK_MODE)
if (USE_EXM_WORK_MODE STREQUAL "ALL_FUNCTION")
elseif (USE_EXM_WORK_MODE STREQUAL "LAUNCH_FUNCTION")
elseif (USE_EXM_WORK_MODE STREQUAL "MONITOR_FUNCTION")
    add_definitions(-DWORK_MODE_MONITOR_ONLY_ENABLED)
else ()
    message(FATAL_ERROR "Invalid work mode USE_EXM_WORK_MODE: ${USE_EXM_WORK_MODE}")
endif()

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_VERBOSE_MAKEFILE ON)

# Tools
set(USE_TOOLS_WAIT_FOR          ON              CACHE BOOL "run as waitfor applet")
set(USE_TOOLS_RESET_SOC         OFF             CACHE BOOL "used to test reset soc interface")
set(USE_TOOLS_PNAME_2_PID       OFF             CACHE BOOL "used to check process name 2 pid interface")
set(USE_TOOLS_SLEEP_FOREVER     OFF             CACHE BOOL "run as never return applet")
set(USE_TOOLS_WATCHDOG_TESTS    OFF             CACHE BOOL "used to test fdbus watchdog")
set(USE_TOOLS_DEPENDENCIES_TEST_TOOLS    OFF     CACHE BOOL "used to test dependencies")

# Log channels
set(USE_LOG_ARALOG_CHANNEL      OFF             CACHE BOOL "use ara log to log")
set(USE_LOG_CONSOLE_CHANNEL     OFF             CACHE BOOL "use console to log")
set(USE_LOG_FILE_CHANNEL        OFF             CACHE BOOL "use file to log")
set(USE_LOG_SLOG2_CHANNEL       ON              CACHE BOOL "use slog2 to log")

# Log Print thread id
set(USE_LOG_PRINT_THREADID      OFF              CACHE BOOL "extra print threadid for log module wchich is not collected in")

if (USE_LOG_ARALOG_CHANNEL)
    print_variable(USE_LOG_ARALOG_CHANNEL)
    add_definitions(-DLOG_ARALOG_ENABLED)
    add_definitions(-DARALOG_LOG_LABLE="PRD")
endif()

if (USE_LOG_CONSOLE_CHANNEL)
    print_variable(USE_LOG_CONSOLE_CHANNEL)
    add_definitions(-DLOG_CONSOLE_ENABLED)
endif()

if (USE_LOG_FILE_CHANNEL)
    print_variable(USE_LOG_FILE_CHANNEL)
    add_definitions(-DLOG_FILE_ENABLED)
endif()

if (USE_LOG_SLOG2_CHANNEL)
    print_variable(USE_LOG_SLOG2_CHANNEL)
    add_definitions(-DLOG_SLOG2_ENABLED)
endif()

if (USE_LOG_PRINT_THREADID)
    print_variable(USE_LOG_PRINT_THREADID)
    add_definitions(-DLOG_PRINT_THREADID_ENABLED)
endif()

# run context
# available values as below:
#     - DEFAULT             default one (ham)
#     - ARA_CORE            run in vrte context
set(USE_RUN_CONTEXT         "DEFAULT"           CACHE STRING "Choose what run context exmd will create")

