# Look if all dependencies are available and set all necessary variables. 

include(CMakeFindDependencyMacro)

# Cmake dependencies
find_dependency(Threads)

# External dependencies
find_dependency(log-framework-if)
find_dependency(core-types)
find_dependency(vrte_crc_lib)
find_dependency(com-someip)
# TODO: Provide own Config.cmake file for pipc
include("${CMAKE_CURRENT_LIST_DIR}/../pipc/pipcTargets.cmake")

# Current directory
get_filename_component(com-communication-manager_CONFIG_DIR "${CMAKE_CURRENT_LIST_FILE}" PATH)
# FTL templates directory
get_filename_component(com-communication-manager_TEMPLATES_DIR "${com-communication-manager_CONFIG_DIR}/../../../templates/com-aap-generator-templates" ABSOLUTE)
set(COM_FTL_DIR ${com-communication-manager_TEMPLATES_DIR})
set(COM_FTL_ARG --ftlpath ${COM_FTL_DIR})

# Providing DSL and FTL info
set(com-communication-manager_DSLS_DIR "${com-communication-manager_CONFIG_DIR}/../../../studioartifacts/dsls")
set(com-communication-manager_COM_DSLS
    "${com-communication-manager_DSLS_DIR}/COM.ecucfgdsl"
    "${COM-SOMEIP_DSLS}")
set(com-communication-manager_COMCLIENT_DSLS "${com-communication-manager_DSLS_DIR}/COMCLIENT.ecucfgdsl")
set(com-communication-manager_FTL_DIRS ${com-communication-manager_TEMPLATES_DIR})

# Providing Secoc arxmls
set(com-communication-manager_ARXML_DIR "${com-communication-manager_CONFIG_DIR}/../../../share/arxmls/base")
set(com-communication-manager_SECOC_ARXMLS 
    "${com-communication-manager_ARXML_DIR}/com-communication-manager-secoc_deployment.arxml" 
    "${com-communication-manager_ARXML_DIR}/com-communication-manager-verification_status_interfaces.arxml")

##### NEW SCHOOL CMAKE 

include("${CMAKE_CURRENT_LIST_DIR}/com-communication-managerTargets.cmake")


##### OLD SCHOOL CMAKE

# Connecting applications to com-communication-manager
#
# Exported variables are:
# com-communication-manager_FOUND           True when com-communication-manager was found
#                                           (exported by cmake automatically, also deprecated variant with COM_COMMUNICATION_MANAGER*)
# com-communication-manager_INCLUDE_DIRS    Include directories of com-communication-manager and its dependencies
#                                           (also deprecated variant with COM_COMMUNICATION_MANAGER_*)
# com-communication-manager_LIBRARIES       All required libraries of com-communication-manager and its dependencies
#                                           (also deprecated variant with COM_COMMUNICATION_MANAGER_*)
# com-communication-manager_TEMPLATES_DIR   The directory of the FTL files required for comapi generation
#                                           (also deprecated variant with COM_COMMUNICATION_MANAGER_*)
# com-communication-manager_VERSION         com-communication-manager version
#                                           (also deprecated variant with COM_COMMUNICATION_MANAGER_*)


# set version of the offered libs
set(com-communication-manager_VERSION )
 
# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")
 
# Include directories
get_filename_component(com-communication-manager_INCLUDE_DIR  "${com-communication-manager_CONFIG_DIR}/../../../include/" ABSOLUTE)
set(com-communication-manager_INCLUDE_DIRS
    ${LOG_FRAMEWORK_IF_INCLUDE_DIRS}
    ${CORE_TYPES_INCLUDE_DIRS}
    ${com-communication-manager_INCLUDE_DIR}
    ${com-communication-manager_INCLUDE_DIR}/com
)

# Add includes of old-school dependencies to the new-school target
target_include_directories(COM::com-communication-manager
    INTERFACE
        "$<BUILD_INTERFACE:${LOG_FRAMEWORK_IF_INCLUDE_DIRS}>"
        "$<BUILD_INTERFACE:${CORE_TYPES_INCLUDE_DIRS}>"
)

# Lib directory
get_filename_component(com-communication-manager_LIBRARY_DIRS "${com-communication-manager_CONFIG_DIR}/../../" ABSOLUTE)

# Find the com-communication-manager libraries, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existence)
# The name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)
find_library(RB_COM_COMMUNICATION_MANAGER NAMES com-communication-manager PATHS ${com-communication-manager_LIBRARY_DIRS})
find_library(PIPC NAMES pipc PATHS ${com-communication-manager_LIBRARY_DIRS})

# List of all libraries (including dependent ones)
# Libs have to be mentioned in reverse order of their dependencies!
# if this list is updated, must also update 'package_info' method (self.cpp_info.libs) of conan recipe 'conanfile.py'
set(com-communication-manager_LIBRARIES
    ${RB_COM_COMMUNICATION_MANAGER}
    ${PIPC}
    ${VRTE_CRC_LIB_LIBRARIES}
    ${LOG_FRAMEWORK_IF_LIBRARIES}
    ${CORE_TYPES_LIBRARIES}
    Threads::Threads
    $<$<PLATFORM_ID:Linux>:rt>
)

# Link libraries of old-school dependencies to the new-school target
target_link_libraries(COM::com-communication-manager
    INTERFACE
        "$<BUILD_INTERFACE:${LOG_FRAMEWORK_IF_LIBRARIES}>"
        "$<BUILD_INTERFACE:${CORE_TYPES_LIBRARIES}>"
)

# Add cmake modules to file
include(${CMAKE_CURRENT_LIST_DIR}/VrteComApi.cmake)

# Set the com-communication-manager-FOUND variable depending on the args of find_package_handle_standard_args
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(com-communication-manager DEFAULT_MSG com-communication-manager_LIBRARIES com-communication-manager_INCLUDE_DIR)
# set the include and library variables as advanced
mark_as_advanced(com-communication-manager_INCLUDE_DIR com-communication-manager_LIBRARY)

# Set deprecated variants of our variables as long as they are still used
set(COM_COMMUNICATION_MANAGER_FOUND             ${com-communication-manager_FOUND})
set(COM_COMMUNICATION_MANAGER_INCLUDE_DIRS      ${com-communication-manager_INCLUDE_DIRS})
set(COM_COMMUNICATION_MANAGER_LIBRARY_DIRS      ${com-communication-manager_LIBRARY_DIRS})
set(COM_COMMUNICATION_MANAGER_LIBRARIES         ${com-communication-manager_LIBRARIES})
set(COM_COMMUNICATION_MANAGER_VERSION           ${com-communication-manager_VERSION})
set(COM_COMMUNICATION_MANAGER_TEMPLATES_DIR     ${com-communication-manager_TEMPLATES_DIR})
