# template date 2021/09/27 16:50
#
# Connecting Applications to CORE_TYPES config
#
# Exported variables are:
# CORE_TYPES_FOUND           True when CORE_TYPES was found
# CORE_TYPES_INCLUDE_DIRS    Include directories of CORE_TYPES and its dependencies
# CORE_TYPES_LIBRARY_DIRS    Library directories of CORE_TYPES and its dependencies
# CORE_TYPES_LIBRARIES       All required libraries of CORE_TYPES and its dependencies
# CORE_TYPES_VERSION         CORE_TYPES version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET CORE_TYPES_EXPORTS OR CORE_TYPES_LINKER_EXPORTS        !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# set version of the offered libs
set(core-types_VERSION 1.0.0)

# libraries need to come with absolute directories
get_filename_component(core-types_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
get_filename_component(core-types_INCLUDE_DIR  "${core-types_CONFIG_DIR}/../../../include/" ABSOLUTE)
get_filename_component(core-types_LIBRARY_DIRS "${core-types_CONFIG_DIR}/../../" ABSOLUTE)

set(core-types_INCLUDE_DIRS ${core-types_INCLUDE_DIR})
find_library(core-types_LIB NAMES core-types PATHS ${core-types_LIBRARY_DIRS} REQUIRED)
set(core-types_LIBRARIES ${core-types_LIB})

# handle the QUIETLY and REQUIRED arguments and set core-types_FOUND to TRUE if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(core-types DEFAULT_MSG core-types_INCLUDE_DIR)

# old style support for exported variables
set(CORE_TYPES_FOUND ${core-types_FOUND})
set(CORE_TYPES_INCLUDE_DIR ${core-types_INCLUDE_DIR})
set(CORE_TYPES_INCLUDE_DIRS ${core-types_INCLUDE_DIRS})
set(CORE_TYPES_LIBRARY_DIRS ${core-types_LIBRARY_DIRS})
set(CORE_TYPES_LIBRARIES ${core-types_LIBRARIES})
set(CORE_TYPES_VERSION ${core-types_VERSION})

# set the CORE_TYPES_INCLUDE_DIR CORE_TYPES_LIBRARY variables as advanced
mark_as_advanced(CORE_TYPES_INCLUDE_DIR)
