cmake_minimum_required(VERSION 3.12)

project (ippc_app CXX C ASM)

set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE BOTH)
find_package(ippc REQUIRED)
find_package(ippc_cfg_mpc REQUIRED)
find_package(ippcinterfacetypes REQUIRED)


add_executable(ippc_app
    ${CMAKE_CURRENT_SOURCE_DIR}/src/receiver.cpp
)

target_include_directories(ippc_app PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

# target_include_directories(ippc_app
#     PRIVATE
#     ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc/inc
#     ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc_cfg/ippc_cfg/inc
#     ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc_cfg/ippc_cfg_mpc/inc
#     ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/ippc_cfg/ippc_cfg_mpc/inc_registry
#     ${CMAKE_CURRENT_SOURCE_DIR}/config/packages/rbdytestapptypes/inc)


target_link_libraries(ippc_app PRIVATE
       ippc::ippc
       ippc_cfg_mpc
       ippcinterfacetypes::ippcinterfacetypes
)

# *****************************************************************************
# Install configuration files for the ProcPersistency process
# Ensure that the specified destination is consistent with ECUCFG_ENV_VAR_ROOTFOLDER.
# install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/gen/softwarecluster_0/str_procpersistency__SoftwareCluster_0_flatcfg.bin
#     DESTINATION /opt/app/mpc4_app/etc/ecu-cfg
# )

install(TARGETS ippc_app
    DESTINATION bin
    COMPONENT ippc_app
    PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
)

vrteb_strip_debug(TARGET_NAME ${PROJECT_NAME} INSTALL_STRIPPED_DIR /${INSTALL_PATH}/opt/app/ippc_app/bin)