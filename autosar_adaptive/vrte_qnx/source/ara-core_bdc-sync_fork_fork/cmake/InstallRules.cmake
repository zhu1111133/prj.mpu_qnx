#=========================================================================================================
# C O P Y R I G H T
#---------------------------------------------------------------------------------------------------------
# (c) [2024-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as well as the communication of its contents
# to others without express authorization is prohibited. Offenders will be held liable for the payment of
# damages. All rights reserved in the event of the grant of a patent, utility model or design.
#=========================================================================================================

include(CMakePackageConfigHelpers)

# copy header files to CMAKE_INSTALL_INCLUDEDIR
install(
    DIRECTORY
    "${PROJECT_SOURCE_DIR}/include/"  # our header files
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    COMPONENT "${package_name}-development"
)

# copy target's build output artifacts to OS dependent locations
# (except includes which just sets a compiler flag with the path)
install(
    TARGETS "${target_name}"
    EXPORT "${package_name}-targets"
    RUNTIME #
    COMPONENT "${package_name}-runtime"
    LIBRARY #
    COMPONENT "${package_name}-runtime"
    NAMELINK_COMPONENT "${package_name}-development"
    ARCHIVE #
    COMPONENT "${package_name}-development"
    INCLUDES #
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)

# create config file that points to targets file
configure_file(
    "${PROJECT_SOURCE_DIR}/cmake/in/core-types-config.cmake.in"
    "${PROJECT_BINARY_DIR}/cmake/${package_name}-config.cmake"
    @ONLY
)

# copy config file for find_package to find
install(
    FILES "${PROJECT_BINARY_DIR}/cmake/${package_name}-config.cmake"
    DESTINATION "${CMAKE_INSTALL_CMAKEDIR}"
    COMPONENT "${package_name}-development"
)

# create version file for find_package to use for version check
write_basic_package_version_file(
    "${package_name}-config-version.cmake"
    COMPATIBILITY SameMajorVersion  # i.e. SemVer
)

# copy version file for find_package to find
install(
    FILES "${PROJECT_BINARY_DIR}/${package_name}-config-version.cmake"
    DESTINATION "${CMAKE_INSTALL_CMAKEDIR}"
    COMPONENT "${package_name}-development"
)

# create and copy targets file detailing exported targets for consumer (pointed to by config file)
install(
    EXPORT "${package_name}-targets"
    NAMESPACE ara::
    DESTINATION "${CMAKE_INSTALL_CMAKEDIR}"
    COMPONENT "${package_name}-development"
)

# support packaging library
if(PROJECT_IS_TOP_LEVEL)
    include(CPack)
endif()
