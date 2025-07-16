#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

cmake_minimum_required(VERSION 3.13.0)

set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${CMAKE_CURRENT_SOURCE_DIR}/cmake/")


project(stm-project-if
    VERSION 10.0.3
    DESCRIPTION "VRTE STM Project Interfaces")

message(STATUS "VRTE State Manager Project Interfaces")
message(STATUS ">>>> -----------------------------------------")
message(STATUS ">>>> PROJECT: ${PROJECT_NAME}")
message(STATUS ">>>> VERSION: ${PROJECT_VERSION}")
message(STATUS ">>>> -----")
message(STATUS ">>>> ARA_VERSION: ${ARA_VERSION}")
message(STATUS ">>>> CM_ACTIVATED: ${CM_ACTIVATED}")
message(STATUS ">>>> -----------------------------------------")

set(CM_ARXML_EXCLUDE_FILTER)
if("${CM_ACTIVATED}" STREQUAL "false")
   set(CM_ARXML_EXCLUDE_FILTER PATTERN "*componentstate*.arxml" EXCLUDE)
endif()

# Install arxml files.
set(ARXML_INSTALL_DIR "share/arxml" CACHE INTERNAL "")
install(DIRECTORY arxml/
        DESTINATION "${ARXML_INSTALL_DIR}"
        FILES_MATCHING PATTERN "*.arxml"
        ${CM_ARXML_EXCLUDE_FILTER})

# Install headers files.
set(INCLUDE_INSTALL_DIR "include" CACHE INTERNAL "")
install(DIRECTORY arxml/
        DESTINATION "${INCLUDE_INSTALL_DIR}"
        FILES_MATCHING PATTERN "*.hpp")

## CMake config files
include(CMakePackageConfigHelpers)
configure_package_config_file(
   "${CMAKE_CURRENT_SOURCE_DIR}/cmake/stm-project-ifConfig.cmake.in"
   "${PROJECT_BINARY_DIR}/find_package/stm-project-ifConfig.cmake"
   INSTALL_DESTINATION "stm-project-if/lib/cmake"
   PATH_VARS
      ARXML_INSTALL_DIR
      INCLUDE_INSTALL_DIR
   NO_CHECK_REQUIRED_COMPONENTS_MACRO)
write_basic_package_version_file(
   "${PROJECT_BINARY_DIR}/find_package/stm-project-ifConfigVersion.cmake"
   COMPATIBILITY AnyNewerVersion
)

# install the package configuration files
install(FILES
        "${PROJECT_BINARY_DIR}/find_package/stm-project-ifConfig.cmake"
        "${PROJECT_BINARY_DIR}/find_package/stm-project-ifConfigVersion.cmake"
        DESTINATION "lib/cmake/stm-project-if"
        COMPONENT dev)
