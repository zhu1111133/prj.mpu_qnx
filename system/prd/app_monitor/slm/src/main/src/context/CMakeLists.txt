add_library(run_context run_contxt.hpp)

target_include_directories(run_context PUBLIC ./)

# WARN: as this VAR will import prebuild directory, put all target_include_directories()
# and target_link_libraries() before this if statement to set the imported directory to 
# the last position. Or like ILog.h it will choose the one in prebuild/ not my own project.
if (USE_RUN_CONTEXT STREQUAL "DEFAULT")

    # generally speaking, executables in /bin/ or /usr/bin/ and libraries in /lib/ or /usr/lib/
    # for some reason, executables may be kept in /mnt/bin ...
    # use RUN_CONTEXT_PREFIX to hide the location details
    if (NOT RUN_CONTEXT_PREFIX)
        set(RUN_CONTEXT_PREFIX "/")
    endif()
    add_definitions(-DRUN_CONTEXT_PREFIX="${RUN_CONTEXT_PREFIX}")

    target_sources(run_context
        PRIVATE
            default/run_contxt.cpp
            default/HamClient.cpp)

    target_link_libraries(run_context PRIVATE ham)
    target_link_libraries(run_context PUBLIC PRD::LOG PRD::FDBUS)
elseif (USE_RUN_CONTEXT STREQUAL "ARA_CORE")
    find_package(core-types CONFIG REQUIRED)
    target_include_directories(run_context PRIVATE ${CORE_TYPES_INCLUDE_DIRS})
    target_link_libraries(run_context PRIVATE ${CORE_TYPES_LIBRARIES})

    print_variable(CORE_TYPES_INCLUDE_DIRS)

    target_sources(run_context
        PRIVATE
            ara_core/run_contxt.cpp
            ara_core/NoGuardClient.cpp)
else ()
    message(FATAL_ERROR "Invalid run context USE_RUN_CONTEXT: ${USE_RUN_CONTEXT}")
endif()

add_library(PRD::RUN_CONTEXT ALIAS run_context)
