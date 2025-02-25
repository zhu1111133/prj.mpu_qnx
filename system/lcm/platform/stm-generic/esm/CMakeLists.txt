set(ESM_LIB esm)

# available values as below:
#     - MASTER              master ecu
#     - SLAVE               slave ecu
if (ECU_ENDPOINT STREQUAL "MASTER")
    set(ECU_ENDPOINT_DIRNAME master)
    list(APPEND ECU_SPECIFIED_FILES
        src/ecu_mode_mgr/master/EcuModeProvider.cpp
        src/ecu_mode_mgr/master/EcuModeHypervisor.cpp)
elseif (ECU_ENDPOINT STREQUAL "SLAVE")
    set(ECU_ENDPOINT_DIRNAME slave)
else ()
    message(FATAL_ERROR "ECU_ENDPOINT not legal: ${ECU_ENDPOINT}")
endif()

add_library(${ESM_LIB} STATIC
    src/ecu_mode_mgr/EcuModeMgrInternal.cpp
    src/ecu_mode_mgr/SocModeInterface.cpp
    src/ecu_mode_mgr/${ECU_ENDPOINT_DIRNAME}/EcuModeMgr.cpp
    src/ITCReporter.cpp
    ${ECU_SPECIFIED_FILES})

# support one soc / two socs only
if (ECU_MODE_HAS_SLAVE)
    target_compile_definitions(${ESM_LIB} PUBLIC ECU_NUM=2)
else ()
    target_compile_definitions(${ESM_LIB} PUBLIC ECU_NUM=1)
endif()

target_include_directories(${ESM_LIB} PUBLIC
    include
    include/esm
    include/esm/ecu_mode_mgr/
    include/esm/ecu_mode_mgr/${ECU_ENDPOINT_DIRNAME}
    ${PY_ENUM_GEN_DIR})

target_link_libraries(${ESM_LIB} PUBLIC
    STM::LOG
    STM::UTILITIES
    STM::IPC
    STM::MCU_PROXY
    STM::MSG_LOOP)

add_library(STM::ESM ALIAS ${ESM_LIB})
