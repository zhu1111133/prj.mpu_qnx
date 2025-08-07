# ABSOLUTE File Path
get_filename_component(STM_PROJECT_DIR . ABSOLUTE)
get_filename_component(PROJECT_ROOT ${STM_PROJECT_DIR}/../../../ ABSOLUTE)
get_filename_component(STM_CORE_DIR ${STM_PROJECT_DIR}/../platform/ ABSOLUTE)

# Root File Path
if ("${TARGET}" STREQUAL "QNX")
    set(VRTE_SDK_ROOT ${PROJECT_ROOT}/autosar_adaptive/vrte_qnx/prebuilds/aarch64/sdk CACHE STRING "vrte sdk root path")
    set(COM_ROOT ${PROJECT_ROOT}/com/vrte_r2408/   CACHE STRING "com root path")
else()
    set(VRTE_SDK_ROOT ${PROJECT_ROOT}/autosar_adaptive/vrte_linux/prebuilds/aarch64/sdk/ CACHE STRING "vrte sdk root path")
    set(COM_ROOT ${PROJECT_ROOT}/com/vrte/         CACHE STRING "com root path")
endif()

# Subdir File Path
set(ARXML_INTEGRATION_PATH ${VRTE_SDK_ROOT}/share/arxml_integration/               CACHE STRING "integration arxml path")
set(VRTE_CFG_PATH ${PROJECT_ROOT}/customers/${OEM}/vrte_cfg/                                CACHE STRING "vrte cfg path")
set(COM_INTERFACE_PATH ${COM_ROOT}/interfaces/                                              CACHE STRING "com interface path")
set(ARXML_EXECUTABLE_PATH ${VRTE_CFG_PATH}/j6e_single_machine/executable/)
# fdbus library path
include(fdbus_path.cmake)

message("----------BEGIN OF filepath OUTPUT------------------------------")
message(STATUS "PROJECT_ROOT                    : ${PROJECT_ROOT}")
message(STATUS "STM_PROJECT_DIR                 : ${STM_PROJECT_DIR}")
message(STATUS "COM_ROOT                        : ${COM_ROOT}")
message(STATUS "COM_INTERFACE_PATH              : ${COM_INTERFACE_PATH}")
message(STATUS "ARXML_INTEGRATION_PATH          : ${ARXML_INTEGRATION_PATH}")
message(STATUS "VRTE_CFG_PATH                   : ${VRTE_CFG_PATH}")
message(STATUS "ARXML_EXECUTABLE_PATH           : ${ARXML_EXECUTABLE_PATH}")
message("----------END OF filepath OUTPUT--------------------------------")