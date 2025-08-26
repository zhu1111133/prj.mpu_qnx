# specify the platform-code position, which may be common for all projects

#set(SDK_VENDOR nvidia)
set(SDK_VENDOR horizon)
# specify the number of chips, has slave means 2 chips
set(ECU_MODE_HAS_SLAVE OFF)

get_filename_component(STM_CORE_DIR ${STM_PROJECT_DIR}/../platform ABSOLUTE)
set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${STM_CORE_DIR}/cmake;${STM_CORE_DIR}/vendors/cmake")
set(STM_ARXML_DIR ${STM_CORE_DIR}/arxml     CACHE STRING "stm local arxml path")
set(LCM_TOOL_ARXML_DIR ${STM_CORE_DIR}/tools/lcm_tester/arxml     CACHE STRING "lcm_tester local arxml path")
# phm flat install directors
set(ARA_PHM_FTL_INSTALL_DIR "${VRTE_SDK_ROOT}/opt/vrte/studioartifacts/ftls/"               CACHE INTERNAL "EcucfgDsl files for phm")
# Specify lcm bianary install prefix path
#set(INSTALL_PREFIX "" CACHE STRING "stm install prefix path")

if(VRTE_VERSION STREQUAL "VRTE_R2408")
    set(ECU_CFG_DSL_ARA_VERSION "ar-21-11-R2408")
    message(STATUS "Use 2408 ecu cfg: . ${ECU_CFG_DSL_ARA_VERSION}")
else()
    set(ECU_CFG_DSL_ARA_VERSION "ar-21-11")
    message(STATUS "ECU_CFG_DSL_ARA_VERSION is set to a different value: ${ECU_CFG_DSL_ARA_VERSION}.")
endif()

# if one chip project, it MUST specify itself as "MASTER" still
# available values as below:
#     - MASTER              master ecu
#     - SLAVE               slave ecu
# SYS_MODE_HOST must be set in every project
# it's used to indicate who takes care of the sysmode
# available values as below:
#     - MCU                 mcu side manages the sysmode
#     - SOC                 soc side manages the sysmode
if(${ECU} STREQUAL "J6E")
    set(ECU_ENDPOINT "MASTER")
    set(SYS_MODE_HOST "MCU")
    set(ECU_VARIANT "j6b_single_machine")
elseif(${ECU} STREQUAL "ORIN-Y")
    set(ECU_ENDPOINT "MASTER")
    set(SYS_MODE_HOST "MCU")
    set(ECU_VARIANT "e0x_eea5.x_machine")
elseif(${ECU} STREQUAL "WAVE3.3_P")
    set(ECU_ENDPOINT "MASTER")
    set(SYS_MODE_HOST "MCU")
elseif(${ECU} STREQUAL "WAVE3.3_S")
    set(ECU_ENDPOINT "SLAVE")
    set(SYS_MODE_HOST "MCU")
elseif(${ECU} STREQUAL "WIN2.0_WS")
    set(ECU_ENDPOINT "MASTER")
    set(SYS_MODE_HOST "MCU")
elseif(${ECU} STREQUAL "J6M")
    set(ECU_ENDPOINT "MASTER")
    set(SYS_MODE_HOST "MCU")
    set(ECU_VARIANT "J6M_ZEEKER")
else ()
    message(FATAL_ERROR "ECU not legal: ${ECU}")
endif()

message("----------BEGIN OF prj set OUTPUT----------")
message(STATUS "SDK_VENDOR                      : ${SDK_VENDOR}")
message(STATUS "ECU_MODE_HAS_SLAVE              : ${ECU_MODE_HAS_SLAVE}")
message(STATUS "ECU_CFG_DSL_ARA_VERSION         : ${ECU_CFG_DSL_ARA_VERSION}")
message(STATUS "ECU Type                        : ${ECU}")
message(STATUS "ECU_ENDPOINT                    : ${ECU_ENDPOINT}")
message(STATUS "SYS_MODE_HOST                   : ${SYS_MODE_HOST}")
message("----------END OF prj set OUTPUT----------")