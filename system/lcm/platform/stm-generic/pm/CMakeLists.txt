set(POWER_MANAGER_LIB power_manager)

add_library(${POWER_MANAGER_LIB} STATIC
    src/CustomResetRequest.cpp
    src/PowerManager.cpp
    src/HeartBeat.cpp
    src/DiagActiveRequest.cpp)

target_include_directories(${POWER_MANAGER_LIB} PUBLIC
    include
    ${PY_ENUM_GEN_DIR})

add_subdirectory(src/${SDK_VENDOR} ${SDK_VENDOR})

target_link_libraries(${POWER_MANAGER_LIB} PUBLIC
    STM::LOG
    STM::UTILITIES
    STM::IPC
    STM::MSG_LOOP
    #STM::MCU_PROXY
    STM::ERROR_REPORT)

add_library(STM::POWER_MGR ALIAS ${POWER_MANAGER_LIB})
