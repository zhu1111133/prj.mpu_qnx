cmake_minimum_required(VERSION 3.12)

# set(EXE_APP_NAME "ippctestapp")
# set(PROJECT_NAME ${EXE_APP_NAME})
project (ippctestapp CXX C ASM)

# find_package(per-lib REQUIRED)
# find_package(exm-executionclient-lib REQUIRED)


add_executable(ippctestapp
        ${CMAKE_CURRENT_SOURCE_DIR}/receiver.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc_cfg/ippc_cfg/src/ippc_cfg.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc_cfg/ippc_cfg_mpc/src/ippc_cfg_mpc.c
        # ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc_hw/ippc_hw_armv7-r.S
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc_hw/ippc_hw_armv8-a.S
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc/ippc_receiver.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc/ippc_receiver_meta.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc/ippc_sender.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc/ippc_sender_meta.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc/ippc_buffer.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc/ippc_buffer_meta.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc/ippc_error_buffer.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc_registry/ippc_registry.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc_registry/ippc_registry_meta.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc_shm/ippc_shm.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc_shm/ippc_shm_sync.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc_shm/ippc_shm_handler.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc_shm/ippc_alloc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/src/ippc_mta/ippc_observer.c)

target_include_directories(ippctestapp
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc_cfg/ippc_cfg/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc_cfg/ippc_cfg_mpc/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc_cfg/ippc_cfg_mpc/inc_registry
    ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/rbdytestapptypes/inc)


# target_link_libraries(ippctestapp PRIVATE
#        ara::per
#        ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
#     # $<$<PLATFORM_ID:Linux>:rt>
#     # $<$<PLATFORM_ID:Linux>:pthread>
# )

# *****************************************************************************
# Install configuration files for the ProcPersistency process
# Ensure that the specified destination is consistent with ECUCFG_ENV_VAR_ROOTFOLDER.
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/softwarecluster_0/str_procpersistency__SoftwareCluster_0_flatcfg.bin
#     DESTINATION /opt/app/mpc4_app/etc/ecu-cfg
# )

install(TARGETS ippctestapp
    DESTINATION bin
    COMPONENT ippctestapp
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)

vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/ippctestapp/bin)