set(MCU_PROXY_LIBRARY mcu_proxy)

set(SOURCE_CODE_PATH_PREFIX ${STM_CORE_DIR}/mcu_proxy)

add_library(${MCU_PROXY_LIBRARY} STATIC
    ${SOURCE_CODE_PATH_PREFIX}/src/McuProxy.cpp
    ${SOURCE_CODE_PATH_PREFIX}/src/SysModeHost.cpp)

target_include_directories(${MCU_PROXY_LIBRARY} PUBLIC
    ${SOURCE_CODE_PATH_PREFIX}/include
    include
    ${COMMON_DIR}
    ${PY_ENUM_GEN_DIR})

target_link_libraries(${MCU_PROXY_LIBRARY} PUBLIC
    STM::LOG
    STM::IPC
    STM::MSG_LOOP)

add_library(STM::MCU_PROXY ALIAS ${MCU_PROXY_LIBRARY})

############ ut library ###############
set(MCU_PROXY_UT_LIBRARY mcu_proxy_ut)

add_library(${MCU_PROXY_UT_LIBRARY}
    McuProxyTest.cpp
    SysModeHostTest.cpp)

target_include_directories(${MCU_PROXY_UT_LIBRARY} PUBLIC
    ${STM_CORE_DIR}/utilities/include)

#target_link_libraries(${MCU_PROXY_UT_LIBRARY} PUBLIC STM::MCU_PROXY)

add_library(STM::MCU_PROXY_UT ALIAS ${MCU_PROXY_UT_LIBRARY})