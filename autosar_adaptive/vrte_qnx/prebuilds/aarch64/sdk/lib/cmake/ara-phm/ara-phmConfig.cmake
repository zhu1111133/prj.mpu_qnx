# Connecting applications to platform-health-management library config
#
# Targets:
# xaap::phm                     The platform-health-management library
# xaap::phm-mock                The mock library for platform-health-management
#
# Variables:
# ARA_PHM_DSL_INSTALL_DIR       The location where the PHM.ecucfgdsl file can be found
# ARA_PHM_FTL_INSTALL_DIR       The location where the ftl files for PHM can be found
#
# DEPRECATED Variables:
# ARA_PHM_FOUND                 True when platform-health-management library was found
# ARA_PHM_INCLUDE_DIRS          Include directories of platform-health-management library and its dependencies
# ARA_PHM_LIBRARIES             All required libraries of platform-health-management library and its dependencies
#
# ARA_PHM_MOCK_INCLUDE_DIRS     Include directories of gmocks for platform-health-management library and its dependencies
# ARA_PHM_MOCK_LIBRARIES        All required libraries of platform-health-management library and its dependencies for mocks


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was ara-phmConfig.cmake.in                            ########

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

# find dependencies
include(CMakeFindDependencyMacro)
find_dependency(core-types REQUIRED)
find_dependency(flatcfg-lib REQUIRED)
find_dependency(log-framework-if CONFIG REQUIRED)

# ara-phm targets
include("${CMAKE_CURRENT_LIST_DIR}/ara-phmTargets.cmake")

check_required_components(ara-phm)

# Get directories for DSL, FTL variables
get_filename_component(ARA_PHM_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
get_filename_component(ARA_PHM_DSL_DIRS "${ARA_PHM_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE)
get_filename_component(ARA_PHM_FTL_DIRS "${ARA_PHM_CONFIG_DIR}/../../../studioartifacts/ftls" ABSOLUTE)

# Directory where DSL files are installed into the conan package
set(ARA_PHM_DSL_INSTALL_DIR "${ARA_PHM_DSL_DIRS}")

# Directory where ftl files are installed into the conan package
set(ARA_PHM_FTL_INSTALL_DIR "${ARA_PHM_FTL_DIRS}")

# set DSL and FTL file paths
set(ara-phm_DSLS 
    "${ARA_PHM_DSL_DIRS}/PHM.ecucfgdsl"
    "${ARA_PHM_DSL_DIRS}/PHMCORE.ecucfgdsl"
)

set(ara-phm_FTL_DIR "${ARA_PHM_FTL_DIRS}")

# DEPRECATED ARA_PHM variables
set(ARA_PHM_LIBRARIES xaap::phm)
get_target_property(ARA_PHM_INCLUDE_DIRS xaap::phm INTERFACE_INCLUDE_DIRECTORIES)

# DEPRECATED ARA_PHM_MOCK variables
set(ARA_PHM_MOCK_LIBRARIES xaap::phm-mock)
get_target_property(ARA_PHM_MOCK_INCLUDE_DIRS xaap::phm-mock INTERFACE_INCLUDE_DIRECTORIES)

# DEPRECATED ARA_PHM_FOUND variable
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(ARA_PHM DEFAULT_MSG ARA_PHM_LIBRARIES ARA_PHM_INCLUDE_DIRS)
