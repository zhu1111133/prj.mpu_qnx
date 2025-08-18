# Connecting Applications to ara-phm-recovery-notification library config
#
# Targets:
# xaap::phm-recovery        The platform-health-management recovery action library
# xaap::phm-recovery-mock   The mock library for platform-health-management recovery action
#
# DEPRECATED Variables:
# ARA_PHM_RECOVERY_NOTIFICATION_FOUND               True when platform-health-management recovery action library was found
# ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIRS        Include directories of platform-health-management recovery action library and its dependencies
# ARA_PHM_RECOVERY_NOTIFICATION_LIBRARIES           All required libraries of platform-health-management recovery action and its dependencies
#
# ARA_PHM_RECOVERY_NOTIFICATION_MOCK_INCLUDE_DIRS   Include directories of gmocks for platform-health-management recovery action and its dependencies
# ARA_PHM_RECOVERY_NOTIFICATION_MOCK_LIBRARIES      All required libraries of platform-health-management recovery action and its dependencies for mocks


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was ara-phm-recovery-notificationConfig.cmake.in                            ########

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
find_dependency(com-communication-manager CONFIG REQUIRED)
find_dependency(core-types REQUIRED)
find_dependency(exm-stateclient-lib CONFIG REQUIRED)
find_dependency(log-framework-if CONFIG REQUIRED)

# ara-phm targets
include("${CMAKE_CURRENT_LIST_DIR}/ara-phm-recovery-notificationTargets.cmake")

check_required_components(ara-phm-recovery-notification)

# DEPRECATED ARA_PHM variables
set(ARA_PHM_RECOVERY_NOTIFICATION_LIBRARIES xaap::phm-recovery)
get_target_property(ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIRS xaap::phm-recovery INTERFACE_INCLUDE_DIRECTORIES)

# DEPRECATED ARA_PHM_MOCK variables
set(ARA_PHM_RECOVERY_NOTIFICATION_MOCK_LIBRARIES xaap::phm-recovery-mock)
get_target_property(ARA_PHM_RECOVERY_NOTIFICATION_MOCK_INCLUDE_DIRS xaap::phm-recovery-mock INTERFACE_INCLUDE_DIRECTORIES)

# DEPRECATED ARA_PHM_RECOVERY_NOTIFICATION_FOUND variable
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(ARA_PHM_RECOVERY_NOTIFICATION DEFAULT_MSG ARA_PHM_RECOVERY_NOTIFICATION_LIBRARIES ARA_PHM_RECOVERY_NOTIFICATION_INCLUDE_DIRS)
