add_subdirectory(esm)
add_subdirectory(pm)
add_subdirectory(launch)
add_subdirectory(sh)

add_subdirectory(update_request)

add_library(stm-generic STATIC
    # FGM
    src/fgm/functiongroupmanagerproject.cpp
    src/fgm/functiongroup.cpp
    src/fgm/functiongroupproject.cpp

    # SM
    src/sm/startupmanager.cpp)

target_include_directories(stm-generic PUBLIC
    ${STM_GEN_DIR}
    ${ARA_PHM_INCLUDE_DIRS}
    ${ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIRS}
    include
    esm/include
    ${PY_ENUM_GEN_DIR}
    ${COMMON_DIR})

set(PLUGINS_STATIC_LINK_PROXY_NAME stm-daemon-plugins)

add_library(${PLUGINS_STATIC_LINK_PROXY_NAME} INTERFACE)

target_link_libraries(stm-generic PUBLIC
    -pthread
    phm_supervised_entity_lib
    execution-manager
    phm
    STM::UTILITIES
    STM::MSG_LOOP
    STM::LOG
    STM::IPC
    STM::SH
    STM::POWER_MGR
    STM::UPDATE_REQUEST
    STM::LAUNCHER
    STM::ESM
    STM::SDK_VENDOR_LIBRARY
    STM::ECUCFG
    STM::PERSIST
    STM::PLUGIN_MGR
    STM::OS_INFRASTRUCTURE
    $<$<PLATFORM_ID:Linux>:${CMAKE_DL_LIBS}>    ## linux library needed
    $<$<PLATFORM_ID:Linux>:rt>                  ## linux library needed
    rb-sm-plugin-if-ecureset-request
    ${PLUGINS_STATIC_LINK_PROXY_NAME}
    STM::COM_API
)

add_subdirectory(extras)
