include(common)

include(vrteb_fs_cli)
include(externalLibraries)

add_subdirectory(${STM_CORE_DIR}/studioartifacts/dsls studioartifacts/dsls)
add_subdirectory(${STM_CORE_DIR}/arxml arxml)
add_subdirectory(${STM_CORE_DIR}/log log)
add_subdirectory(${STM_CORE_DIR}/msg_loop msg_loop)
add_subdirectory(${STM_CORE_DIR}/ipc ipc)
add_subdirectory(${STM_CORE_DIR}/utilities utilities)
add_subdirectory(${STM_CORE_DIR}/ecucfg ecucfg)
add_subdirectory(${STM_CORE_DIR}/persistency persistency)
add_subdirectory(${STM_CORE_DIR}/pluginmanager pluginmanager)

#add_subdirectory(${STM_CORE_DIR}/mcu_proxy mcu_proxy)

add_subdirectory(${STM_CORE_DIR}/stm-generic stm-generic)

add_subdirectory(${STM_CORE_DIR}/vendors/${SDK_VENDOR} vendors/${SDK_VENDOR})

add_subdirectory(${STM_CORE_DIR}/tools/lcm_tester lcm_tester)