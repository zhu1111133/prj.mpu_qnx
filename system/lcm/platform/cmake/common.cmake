include(local_options OPTIONAL)
include(default_options)

include(py_enum_generator)

set(COMMON_DIR ${STM_CORE_DIR}/common)

set(STM_GEN_DIR ${CMAKE_CURRENT_BINARY_DIR}/_gen)

set(PY_ENUM_GEN_DIR ${STM_GEN_DIR}/include/gen)

option(GENERATE_MAPFILE "Enable map file generation" ON)

set(CMAKE_SKIP_INSTALL_ALL_DEPENDENCY true)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# available values as below:
#     - MASTER              master ecu
#     - SLAVE               slave ecu
if (ECU_ENDPOINT STREQUAL "MASTER")
elseif (ECU_ENDPOINT STREQUAL "SLAVE")
else ()
    message(FATAL_ERROR "ECU_ENDPOINT not legal: ${ECU_ENDPOINT}")
endif()

if (ECU_MODE_HAS_SLAVE)
    add_definitions(-DECU_MODE_HAS_SLAVE)
endif()

if (ECU_ENDPOINT STREQUAL "MASTER")
    add_definitions(-DECU_EP_MASTER)
endif()

if (SDK_VENDOR STREQUAL "horizon")
    add_definitions(-DHW_PLATFORM_HR)
elseif (SDK_VENDOR STREQUAL "nvidia")
    add_definitions(-DHW_PLATFORM_NV)
endif()

# available values as below:
#     - MCU                 mcu side manages the sysmode
#     - SOC                 soc side manages the sysmode
if (SYS_MODE_HOST STREQUAL "MCU")
elseif (SYS_MODE_HOST STREQUAL "SOC")
else ()
    message(FATAL_ERROR "SYS_MODE_HOST not legal: ${SYS_MODE_HOST}")
endif()

if (SYS_MODE_HOST STREQUAL "SOC")
    add_definitions(-DSYS_MODE_HOST_SOC)
endif()

if(USE_MANUALLY_DEBUG)
    add_definitions(-DUSE_MANUALLY_DEBUG)
endif()

option(BUILD_STATIC_LIBS "Build plugins as static libs" ON)
if(BUILD_STATIC_LIBS)
    add_definitions(-DSTM_USES_STATIC_LINKING)
endif()

generate_py_enum(
    INPUT_DIR
        ${STM_CORE_DIR}/py_enum
    DEFAULT_NS
        stm
)

include(${SDK_VENDOR})

get_filename_component(STM_GENERIC_DIR ${STM_CORE_DIR}/stm-generic ABSOLUTE)


