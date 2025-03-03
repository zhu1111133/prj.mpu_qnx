set(USE_STR_MODE                OFF                 CACHE BOOL "Enable STR mode")
set(USE_COM_MODE                "SIGNAL"            CACHE STRING "use SIGTERM(15) to receive lcm notification")

set(USE_PARSER_FORMAT           "FLATBUFFERS"       CACHE STRING "which format is going to be parsed in runtime")

set(DEBUG_LEVEL                 "DEBUG_LEVEL_DEBUG" CACHE STRING "debug type")
set(TARGET_ARCH                 "arm")
set(FDBUS_VERSION               "VRTE_FDBUS"        CACHE STRING "Choose the name of FDBUS")
set(PRD_EXE_NAME                "app_monitor"       CACHE STRING "Choose the name of prd module for executable")
set(USE_TOOLS_WAIT_FOR          OFF                 CACHE BOOL "run as waitfor applet")
#logs
set(USE_LOG_ARALOG_CHANNEL      ON                  CACHE BOOL "use ara log to log")
set(USE_LOG_CONSOLE_CHANNEL     OFF                 CACHE BOOL "use console to log")
set(USE_LOG_FILE_CHANNEL        OFF                 CACHE BOOL "use file to log")
set(USE_LOG_SLOG2_CHANNEL       OFF                 CACHE BOOL "use slog2 to log")
set(USE_RUN_CONTEXT             "ARA_CORE"          CACHE STRING "Choose what run context exmd will create")

# Log Print thread id
set(USE_LOG_PRINT_THREADID      ON              CACHE BOOL "extra print threadid for log module wchich is not collected in")

