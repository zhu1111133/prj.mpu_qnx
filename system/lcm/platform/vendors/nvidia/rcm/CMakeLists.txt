set(RCM_LIB rcm_trigger)

add_library(${RCM_LIB} STATIC
    src/RCMTrigger.cpp
    )

target_include_directories(${RCM_LIB} PUBLIC
    include)

target_link_libraries(${RCM_LIB} PUBLIC
    STM::LOG
    STM::ESM
    STM::IPC
    STM::OS_INFRASTRUCTURE)

add_library(STM::RCM ALIAS ${RCM_LIB})
