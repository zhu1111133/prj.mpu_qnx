# @copyright 2023 Robert Bosch GmbH. All rights reserved.

include(CMakePackageConfigHelpers)

# copy header files to CMAKE_INSTALL_INCLUDEDIR
install(
    DIRECTORY
    "${PROJECT_SOURCE_DIR}/include/${ARA_VERSION_FOLDER}/"  # our header files
    "${PROJECT_BINARY_DIR}/include/${ARA_VERSION_FOLDER}/"  # generate header files
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    COMPONENT ${package_name}-development
)

# copy targets' build output artifacts to OS dependent locations (except includes)
install(
    TARGETS ${target_name}
    EXPORT ${package_name}-targets
    RUNTIME #
    COMPONENT ${package_name}-runtime
    LIBRARY #
    COMPONENT ${package_name}-runtime
    NAMELINK_COMPONENT ${package_name}-development
    ARCHIVE #
    COMPONENT ${package_name}-development
    INCLUDES #
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)

# create config file that points to targets file
configure_package_config_file(
    "${PROJECT_SOURCE_DIR}/cmake/in/InstallConfig.cmake.in"
    "${PROJECT_BINARY_DIR}/cmake/${package_name}-config.cmake"
    INSTALL_DESTINATION "${ARA_PER_INSTALL_CMAKEDIR}"
    PATH_VARS ARA_PER_INSTALL_STUDIODIR
    NO_CHECK_REQUIRED_COMPONENTS_MACRO
)

# copy config file for find_package to find
install(
    FILES "${PROJECT_BINARY_DIR}/cmake/${package_name}-config.cmake"
    DESTINATION "${ARA_PER_INSTALL_CMAKEDIR}"
    COMPONENT ${package_name}-development
)

# create helper file that converts STUDIO variables in config file to json
configure_file(
    "${PROJECT_SOURCE_DIR}/cmake/in/StudioVarsToJson.cmake.in"
    "${PROJECT_BINARY_DIR}/cmake/${package_name}-studio-vars-to-json.cmake"
    @ONLY
)

# copy helper file for conanfile.py to find when running package_info
install(
    FILES "${PROJECT_BINARY_DIR}/cmake/${package_name}-studio-vars-to-json.cmake"
    DESTINATION "${ARA_PER_INSTALL_CMAKEDIR}"
    COMPONENT ${package_name}-development
)

# create version file for find_package to use for version check
write_basic_package_version_file(
    "${package_name}-config-version.cmake"
    COMPATIBILITY SameMajorVersion  # i.e. SemVer
)

# copy version file for find_package to find
install(
    FILES "${PROJECT_BINARY_DIR}/${package_name}-config-version.cmake"
    DESTINATION "${ARA_PER_INSTALL_CMAKEDIR}"
    COMPONENT ${package_name}-development
)

# create and copy targets file detailing exported targets for consumer (pointed to by config file)
install(
    EXPORT ${package_name}-targets
    NAMESPACE ara::
    DESTINATION "${ARA_PER_INSTALL_CMAKEDIR}"
    COMPONENT ${package_name}-development
)

# support packaging library
if(PROJECT_IS_TOP_LEVEL)
    include(CPack)
endif()
