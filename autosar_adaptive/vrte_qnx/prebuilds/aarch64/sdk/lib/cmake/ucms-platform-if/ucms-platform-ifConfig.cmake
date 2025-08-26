
####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was ucms-platform-ifConfig.cmake.in                            ########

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

# get the path of arxml directory. Set the path and check if it exists.
set_and_check(UCMS_PLATFORM_IF_ARXML_DIR  "${PACKAGE_PREFIX_DIR}/share/arxml")

# UCMS Service Interface
set_and_check(UCMS_PLATFORM_IF_ARXML_FILES
    "${PACKAGE_PREFIX_DIR}/share/arxml/ucm-pkgmanager.arxml")

# Set the path to DSL files and check if it exists.
set_and_check(UCMS_PLATFORM_IF_DSLDIR "${PACKAGE_PREFIX_DIR}/studioartifacts/dsls")

# Set the path of header files location
set_and_check(UCMS_PLATFORM_IF_INCLUDE_DIR "${PACKAGE_PREFIX_DIR}/include")

# Public variable for users to generate SWC Manifest and UCMS configuration
set(UCMS_PLATFORM_IF_DSL_FILES
    "${PACKAGE_PREFIX_DIR}/studioartifacts/dsls/upd.ecucfgdsl"
    "${PACKAGE_PREFIX_DIR}/studioartifacts/dsls/ucms.ecucfgdsl"
    "${PACKAGE_PREFIX_DIR}/studioartifacts/dsls/ucms_ipc.ecucfgdsl"
)

file(GLOB dsl_files "${PACKAGE_PREFIX_DIR}/studioartifacts/dsls/*.ecucfgdsl")
foreach(dslfile IN LISTS dsl_files)
    get_filename_component(justfilename ${dslfile} NAME_WE)
    string(TOUPPER ${justfilename} fnameupper)
    set(UCMS_PLATFORM_IF_DSL_${fnameupper} ${dslfile})
endforeach()

include("${CMAKE_CURRENT_LIST_DIR}/supp-ucms-platform-if.cmake")

check_required_components("ucms-platform-if")
