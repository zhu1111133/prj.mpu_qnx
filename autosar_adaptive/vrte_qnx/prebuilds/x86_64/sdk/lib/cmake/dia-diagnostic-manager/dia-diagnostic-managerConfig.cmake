# @copyright 2019-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#[[.rst:
Config file for the dia-diagnostic-manager
----------------------------------------------

This is a [modern CMake](https://cliutils.gitlab.io/modern-cmake/) package.
Therefore it does not export its libraries by defining some variables (like
`DIA_DIAGNOSTIC_MANAGER_LIBRARIES`) but instead directly exports them as a
CMake target, so that you can directly add them as a dependency to your
targets using `target_link_libraries()` with such technicalities as include
paths automatically being set.

Files that are not targets (e.g. ARXML interface descriptions) are exported as
variables.

The package provides the following additional components:

``VrteDiaTypedApi``
    Provides a CMake command that can be used to generate a library for your
    typed ara::diag interfaces. Documentation available in the
    "VrteDiaTypedApi.cmake" file.

Exported Targets
^^^^^^^^^^^^^^^^

The following targets are available:

``dia-diagnostic-manager::rb-diag``
    The library rb-diag provides ara::diag API.

Exported Variables
^^^^^^^^^^^^^^^^^^

``DIA_DIAGNOSTIC_MANAGER_GENERIC_INTERFACES_ARXMLS``
    Interface descriptions of those ara::com interfaces which do not depend on
    the project-specific diagnostic configuration (DEXT).

``DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_MANIFEST_ARXMLS``
    AUTOSAR component description of the dia-diagnostic-manager::rb-diag

``DIA_DIAGNOSTIC_MANAGER_DAEMON_MANIFEST_ARXMLS``
    AUTOSAR component and executable description of the dia-diagnostic-manager
    daemon

``dia-diagnostic-manager_DSLS``
    Ecucfgdsl files to generate the configuration for the dia-diagnostic-manager

``dia-diagnostic-manager_COMMUNICATION_DEPLOYMENT_GENERATOR``
    Model update script to generate the necessary communication deployment for dia-diagnostic-manager

#]]

# Find dependencies
include(CMakeFindDependencyMacro)
find_dependency(com-communication-manager CONFIG)
find_dependency(core-types CONFIG)
find_dependency(exm-executionclient-lib CONFIG)
find_dependency(flatcfg-lib CONFIG)
find_dependency(log-framework-if CONFIG)

if(NOT DIA_DIAGNOSTIC_MANAGER_SOURCE_BUILD)
    # Add the targets files
    include("${CMAKE_CURRENT_LIST_DIR}/dia-diagnostic-managerTargets.cmake")
endif()

# Public old school CMake dependencies
target_include_directories(dia-diagnostic-manager::rb-diag
    INTERFACE
        ${core-types_INCLUDE_DIRS}
)
target_link_libraries(dia-diagnostic-manager::rb-diag
    INTERFACE
        "$<BUILD_INTERFACE:${core-types_LIBRARIES}>"
        "$<BUILD_INTERFACE:${com-communication-manager_LIBRARIES}>"
        "$<BUILD_INTERFACE:${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}>"
        "$<BUILD_INTERFACE:${flatcfg-lib_LIBRARIES}>"
        "$<BUILD_INTERFACE:${LOG_FRAMEWORK_IF_LIBRARIES}>"
)

# Insert init code from configure_package_config_file() here

####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was dia-diagnostic-managerConfig.cmake.in                            ########

get_filename_component(PACKAGE_PREFIX_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../" ABSOLUTE)

macro(set_and_check _var _file)
  set(${_var} "${_file}")
  if(NOT EXISTS "${_file}")
    message(FATAL_ERROR "File or directory ${_file} referenced by variable ${_var} does not exist !")
  endif()
endmacro()

macro(check_required_components _NAME)
  foreach(comp ${${_NAME}_FIND_COMPONENTS})
    if(NOT ${_NAME}_${comp}_FOUND)
      if(${_NAME}_FIND_REQUIRED_${comp})
        set(${_NAME}_FOUND FALSE)
      endif()
    endif()
  endforeach()
endmacro()

####################################################################################

# Provide the path to our non-project-specific ara::com interface description
if(NOT DIA_DIAGNOSTIC_MANAGER_SOURCE_BUILD)
    set_and_check(DIA_DIAGNOSTIC_MANAGER_ARXML_DIR "${PACKAGE_PREFIX_DIR}/share/arxml/base/dia-diagnostic-manager")

    set(DIA_DIAGNOSTIC_MANAGER_GENERIC_INTERFACES_ARXMLS
        "${DIA_DIAGNOSTIC_MANAGER_ARXML_DIR}/dia-diagnostic-manager-rb-dm_dcm.arxml"
    )

    set(DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_COMPONENTS_ARXMLS
        "${DIA_DIAGNOSTIC_MANAGER_ARXML_DIR}/dia-diagnostic-manager-rb_diag.arxml"
        "${DIA_DIAGNOSTIC_MANAGER_ARXML_DIR}/dia-diagnostic-manager-rb_diag-composition.arxml"
    )

    set(DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INTERFACES_ARXMLS
        "${DIA_DIAGNOSTIC_MANAGER_ARXML_DIR}/dia-diagnostic-manager-rb_diag-interfaces.arxml"
    )

    set(DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INTERFACES_DEPLOYMENT_ARXMLS
        "${DIA_DIAGNOSTIC_MANAGER_ARXML_DIR}/dia-diagnostic-manager-rb_diag-interfaces-deployment.arxml"
    )

    set(DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_MANIFEST_ARXMLS
        ${DIA_DIAGNOSTIC_MANAGER_GENERIC_INTERFACES_ARXMLS}
        ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_COMPONENTS_ARXMLS}
        ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INTERFACES_ARXMLS}
        ${DIA_DIAGNOSTIC_MANAGER_LIB_RB_DIAG_INTERFACES_DEPLOYMENT_ARXMLS}
    )

    set(DIA_DIAGNOSTIC_MANAGER_DAEMON_MANIFEST_ARXMLS
        ${DIA_DIAGNOSTIC_MANAGER_GENERIC_INTERFACES_ARXMLS}
        "${DIA_DIAGNOSTIC_MANAGER_ARXML_DIR}/dia-diagnostic-manager-dia_vrteplugin_dcm.arxml"
        "${DIA_DIAGNOSTIC_MANAGER_ARXML_DIR}/dia-diagnostic-manager-dia_vrteplugin_dem.arxml"
        "${DIA_DIAGNOSTIC_MANAGER_ARXML_DIR}/dia-diagnostic-manager-dia_vrteplugin_rbdiag_eventmanagement.arxml"
        "${DIA_DIAGNOSTIC_MANAGER_ARXML_DIR}/dia-diagnostic-manager-dia_vrteplugin_rbdiag_udsservices.arxml"
        "${DIA_DIAGNOSTIC_MANAGER_ARXML_DIR}/dia-diagnostic-manager-rb_dm-executable.arxml"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_extended_udsservices.arxml"
        "${RB_DIAGNOSTIC_MANAGER_SOURCE_DIR}/arxml/${ARA_VERSION}/dia-diagnostic-manager-dia_vrteplugin_extended_udsservices_interfaces.arxml"
    )
endif()

# Provide the paths to our CommunicationDeployment
if(NOT DIA_DIAGNOSTIC_MANAGER_SOURCE_BUILD)
    set_and_check(${CMAKE_FIND_PACKAGE_NAME}_COMMUNICATION_DEPLOYMENT_GENERATOR "${PACKAGE_PREFIX_DIR}/share/arxml/src/generator/dia/CommunicationDeployment.java")
endif()

# Provide the paths to our DSLs
if(NOT DIA_DIAGNOSTIC_MANAGER_SOURCE_BUILD)
    set_and_check(${CMAKE_FIND_PACKAGE_NAME}_DSL_DIR "${PACKAGE_PREFIX_DIR}/studioartifacts/dsls")

    # Public variable for users to generate our configuration
    set(${CMAKE_FIND_PACKAGE_NAME}_DSLS
        "${${CMAKE_FIND_PACKAGE_NAME}_DSL_DIR}/ARADIAGD.ecucfgdsl"
        "${${CMAKE_FIND_PACKAGE_NAME}_DSL_DIR}/LIBARADIAG.ecucfgdsl"
    )
endif()


# Additional component VrteDiaTypedApi
if("VrteDiaTypedApi" IN_LIST ${CMAKE_FIND_PACKAGE_NAME}_FIND_COMPONENTS)
    # Private variable. Users should use the add_vrte_diagapi_library() CMake function.
    set_and_check(${CMAKE_FIND_PACKAGE_NAME}_FTL_DIR "${PACKAGE_PREFIX_DIR}/studioartifacts/ftls")

    # Add our find modules to the path
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}")

    # Make VrteDiaTypedApi() available
    include(VrteDiaTypedApi)

    # Check if we have everything we need for VrteDiaTypedApi
    if(VrteDiaTypedApi_FOUND)
        set(${CMAKE_FIND_PACKAGE_NAME}_VrteDiaTypedApi_FOUND TRUE)
    endif()
endif()


# Check whether all components required by find_package() have been found
check_required_components(${CMAKE_FIND_PACKAGE_NAME})
