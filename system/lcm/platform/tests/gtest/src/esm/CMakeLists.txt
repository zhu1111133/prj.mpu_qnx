# set(ESM_LIB esm)

# set(SOURCE_CODE_PATH_PREFIX ${STM_CORE_DIR}/stm-generic/esm)

# # available values as below:
# #     - MASTER              master ecu
# #     - SLAVE               slave ecu
# if (ECU_ENDPOINT STREQUAL "MASTER")
#     set(ECU_ENDPOINT_DIRNAME master)
#     list(APPEND ECU_SPECIFIED_FILES
#         ${SOURCE_CODE_PATH_PREFIX}/src/ecu_mode_mgr/master/EcuModeHypervisor.cpp)        
# elseif (ECU_ENDPOINT STREQUAL "SLAVE")
#     set(ECU_ENDPOINT_DIRNAME slave)
# else ()
#     message(FATAL_ERROR "ECU_ENDPOINT not legal: ${ECU_ENDPOINT}")
# endif()

# add_library(${ESM_LIB} STATIC
#     ${SOURCE_CODE_PATH_PREFIX}/src/ecu_mode_mgr/EcuModeMgrInternal.cpp
#     ${SOURCE_CODE_PATH_PREFIX}/src/ecu_mode_mgr/${ECU_ENDPOINT_DIRNAME}/SysModeMgr.cpp
#     ${ECU_SPECIFIED_FILES}
#     EcuModeMgrTest.cpp)

# # support one soc / two socs only
# if (ECU_MODE_HAS_SLAVE)
#     target_compile_definitions(${ESM_LIB} PUBLIC ECU_NUM=2)
# else ()
#     target_compile_definitions(${ESM_LIB} PUBLIC ECU_NUM=1)
# endif()

# target_include_directories(${ESM_LIB} PUBLIC
#     ${COMMON_DIR}
#     ${SOURCE_CODE_PATH_PREFIX}/include
#     ${SOURCE_CODE_PATH_PREFIX}/include/esm
#     ${SOURCE_CODE_PATH_PREFIX}/include/esm/ecu_mode_mgr/
#     ${SOURCE_CODE_PATH_PREFIX}/include/esm/ecu_mode_mgr/${ECU_ENDPOINT_DIRNAME}
#     ${PY_ENUM_GEN_DIR})

# target_link_libraries(${ESM_LIB} PUBLIC
#     STM::LOG
#     STM::UTILITIES
#     STM::IPC
#     STM::MSG_LOOP)

# add_library(STM::ESM ALIAS ${ESM_LIB})
