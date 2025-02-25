set(MCU_PROXY_LIBRARY mcu_proxy)

add_library(${MCU_PROXY_LIBRARY} STATIC
    src/McuProxy.cpp
    src/SysModeHost.cpp
    )

target_include_directories(${MCU_PROXY_LIBRARY} PUBLIC
    include
    ${COMMON_DIR}
    ${PY_ENUM_GEN_DIR})

target_link_libraries(${MCU_PROXY_LIBRARY} PUBLIC
    STM::LOG
    STM::IPC
    STM::PERSIST
    STM::MSG_LOOP)

add_library(STM::MCU_PROXY ALIAS ${MCU_PROXY_LIBRARY})
