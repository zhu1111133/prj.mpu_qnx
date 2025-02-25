set(SRC_UTILS1
    src/Mutex.cpp
    src/Time.cpp
    src/Expectations.cpp
    src/ProcessLimits.cpp
    src/Thread.cpp
    src/Timeout.cpp
    src/SchedulingParameters.cpp
    CACHE STRING "Sources for utils")

add_library (prd_utils ${SRC_UTILS1})
add_library (PRD::UTILS ALIAS prd_utils)

target_link_libraries (prd_utils PRD::LOG)

# as used in shared libraries.
set_target_properties(prd_utils PROPERTIES POSITION_INDEPENDENT_CODE True)

target_include_directories(prd_utils PUBLIC
    ./inc/
    ${COMMON_DIR})
