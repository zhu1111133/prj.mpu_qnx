
####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was ucm-vpkgmanagerConfig.cmake.in                            ########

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
# set version of the offered libs
set(UCM_VPKGMANAGER_VERSION 10.7.1)

# get the path of arxml directory. Set the path and check if it exists.
set_and_check(UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR  "${PACKAGE_PREFIX_DIR}/share/arxml")

# UCM Master Service Interface
set_and_check(UCM_VPKGMANAGER_INTERFACES_ARXML
     "${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/ucm-vpkgmanager_vehicle-package-management_instance.arxml")
     
# Sample Vehicle Driver Service Interface
set_and_check(UCM_VDA_INTERFACES_ARXML
     "${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/ucm-vpkgmanager_vehicle-driver-interface_instance.arxml")


# Service Vehicle State Manager Interface
set_and_check(UCM_VSM_INTERFACES_ARXML
     "${UCM_VPKGMANAGER_INTERFACES_CONFIG_DIR}/ucm-vpkgmanager_vehicle-state-manager_instance.arxml")

set(UCM_VPKGMANAGER_VRTE_INCLUDE_DIR  "")
set(UCM_VPKGMANAGER_VRTE_INCLUDE_DIRS "")

check_required_components("ucm-vpkgmanager")
