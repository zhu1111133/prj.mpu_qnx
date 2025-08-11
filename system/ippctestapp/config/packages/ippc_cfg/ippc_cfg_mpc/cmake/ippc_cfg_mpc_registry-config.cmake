# include_guard()

# get_filename_component(_PACKAGE_PREFIX_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../" ABSOLUTE)

# if (TARGET ippc_cfg_mpc::registry)
#     return()
# endif()


# include(CMakeFindDependencyMacro)

# find_dependency(ippc_cfg_mpc REQUIRED)

# find_dependency(rbdytestapptypes REQUIRED)
# add_library(ippc_cfg_mpc_registry INTERFACE IMPORTED)

# target_include_directories(ippc_cfg_mpc_registry
#     INTERFACE
#         ${_PACKAGE_PREFIX_DIR}/inc_registry
# )

# target_link_libraries(ippc_cfg_mpc_registry
#     INTERFACE
#         ippc::ippc
#         ippc::ippc_cfg_mpc
#         rbdytestapptypes::rbdytestapptypes
#         )

# add_library(ippc_cfg_mpc::registry ALIAS ippc_cfg_mpc_registry)

# unset(_PACKAGE_PREFIX_DIR)
