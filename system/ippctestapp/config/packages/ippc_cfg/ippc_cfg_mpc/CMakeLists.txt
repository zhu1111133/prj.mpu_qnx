# cmake_minimum_required(VERSION 3.21)

# set(COMPONENT_NAME "ippc_cfg_mpc")

# project(${COMPONENT_NAME} C)


# find_package(ippc REQUIRED)


# if (CMAKE_C_COMPILER_ID STREQUAL "qcc")
#     add_library(${COMPONENT_NAME} SHARED src/ippc_cfg_mpc.c)

#     target_link_libraries(${COMPONENT_NAME}
#         PUBLIC
#             ippc::ippc
#     )

#     target_include_directories(${COMPONENT_NAME}
#         PUBLIC
#             $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>
#             $<INSTALL_INTERFACE:include>
#     )

# elseif (CMAKE_C_COMPILER_ID STREQUAL "TIClang")
#     add_library(${COMPONENT_NAME} STATIC src/ippc_cfg_mpc.c)

#     target_link_libraries(${COMPONENT_NAME}
#         PUBLIC
#             ippc::ippc
#     )

#     target_include_directories(${COMPONENT_NAME}
#         PUBLIC
#             $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>
#             $<INSTALL_INTERFACE:include>
#     )

# else()
#     add_library(${COMPONENT_NAME} INTERFACE)

#     target_include_directories(${COMPONENT_NAME}
#         INTERFACE
#             $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>
#             $<INSTALL_INTERFACE:include>
#     )

#     target_link_libraries(${COMPONENT_NAME}
#         INTERFACE
#             ippc::ippc
#     )

# endif()


# add_library(${COMPONENT_NAME}::${COMPONENT_NAME} ALIAS ${COMPONENT_NAME})

# # Install
# include(GNUInstallDirs)

# # install the target related to export-set
# install(TARGETS ${COMPONENT_NAME})

# # Install all header files in the package
# install(DIRECTORY inc/
#     DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
#     PATTERN "*_prv*" EXCLUDE
# )

# if (CMAKE_C_COMPILER_ID STREQUAL "ghsarm")
#     install(DIRECTORY inc_registry/
#         DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/../inc_registry
#         PATTERN "*_prv*" EXCLUDE
#     )

#     install(
#         FILES ${CMAKE_CURRENT_SOURCE_DIR}/cmake/${COMPONENT_NAME}_registry-config.cmake
#         DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${COMPONENT_NAME}
#     )
# endif()

# # Install cfg files in the package
# install(DIRECTORY cfg/
#     DESTINATION cfg
# )

# # Registry test only. For SCA (QAC) checks before CSW.
# if (CMAKE_C_COMPILER_ID STREQUAL "ghsarm")
# # add_subdirectory(registry_test)
# endif()
