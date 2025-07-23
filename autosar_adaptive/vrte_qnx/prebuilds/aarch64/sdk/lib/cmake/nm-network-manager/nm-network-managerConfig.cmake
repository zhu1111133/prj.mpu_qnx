# CMake package configuration for nm-network-manager
#
# Exported variables are:
# NM_NETWORK_MANAGER_FOUND     True when nm-network-manager was found
# NM_NETWORK_MANAGER_ARXML_DIR Directory path with arxml provided by nm-network-manager
# NM_NETWORK_MANAGER_ARXMLS    List of arxml file paths provided by nm-network-manager
# nm-network-manager_DSLS      Ecucfgdsl files to generate the configuration for the nm-network-manager

# Insert init code from configure_package_config_file() here

####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was nm-network-managerConfig.cmake.in                            ########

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

# Specify the path of the arxml file provided by nm-network-manager
set_and_check(NM_NETWORK_MANAGER_ARXML_DIR "${PACKAGE_PREFIX_DIR}/share/arxml/base")
set(NM_NETWORK_MANAGER_ARXMLS
    "${NM_NETWORK_MANAGER_ARXML_DIR}/nm-aap-network-manager-network_state.hadl"
    "${NM_NETWORK_MANAGER_ARXML_DIR}/nm-aap-network-manager-network_state.arxml"
    "${NM_NETWORK_MANAGER_ARXML_DIR}/Deployment.arxml"
)

# Provide the paths to our DSLs
set_and_check(${CMAKE_FIND_PACKAGE_NAME}_DSL_DIR "${PACKAGE_PREFIX_DIR}/studioartifacts/dsls")

# Public variable for users to generate our configuration
set(${CMAKE_FIND_PACKAGE_NAME}_DSLS
    "${${CMAKE_FIND_PACKAGE_NAME}_DSL_DIR}/NM.ecucfgdsl"
)

# Check whether all components required by find_package() have been found
check_required_components(${CMAKE_FIND_PACKAGE_NAME})
