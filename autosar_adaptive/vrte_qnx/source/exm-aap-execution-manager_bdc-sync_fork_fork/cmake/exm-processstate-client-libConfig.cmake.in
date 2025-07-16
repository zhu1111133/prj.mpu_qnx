# template date 2019/02/28 13:50
#
# Connecting Applications to ProcessDataBaseClient and ProcessStateClient library
#
# Exported variables are:
# EXM_PROCESSSTATE_CLIENT_LIB_FOUND           True when ProcessDataBaseClient and ProcessStateClient library was found
# EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIRS    Include directories of ProcessDataBaseClient and ProcessStateClient and their dependencies
# EXM_PROCESSSTATE_CLIENT_LIB_LIBRARY_DIRS    Library directories of ProcessDataBaseClient and ProcessStateClient and their dependencies
# EXM_PROCESSSTATE_CLIENT_LIB_LIBRARIES       All required libraries of ProcessDataBaseClient and ProcessStateClient and their dependencies
# EXM_PROCESSSTATE_CLIENT_LIB_VERSION         ProcessDataBaseClient and ProcessStateClient library version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET RB-EXM_EXPORTS OR RB-EXM_LINKER_EXPORTS        !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# build the current directory path
get_filename_component(EXM_PROCESSSTATE_CLIENT_LIB_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIR  "${EXM_PROCESSSTATE_CLIENT_LIB_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(EXM_PROCESSSTATE_CLIENT_LIB_LIBRARY_DIRS "${EXM_PROCESSSTATE_CLIENT_LIB_CONFIG_DIR}/../../" ABSOLUTE)

# find the EXM_PROCESSSTATE_CLIENT_LIB library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)


###########################################################
########### Add Secondary level dependencies ##############
find_package(core-types)
if(core-types_FOUND)
    message(STATUS "core-types was found")
else()
    message(FATAL_ERROR "ara-core was not found, please check your dependency config file!")
endif()

###########################################################
################ build list of all libraries ##############

find_library( EXM_PROCESSSTATE_CLIENT_LIB_LIBRARY NAMES xaap-processstate-client PATHS ${EXM_PROCESSSTATE_CLIENT_LIB_LIBRARY_DIRS})
list(  APPEND EXM_PROCESSSTATE_CLIENT_LIB_LIBRARY "${core-types_LIBRARIES}")

set(EXM_PROCESSSTATE_CLIENT_LIB_LIBRARIES
    ${EXM_PROCESSSTATE_CLIENT_LIB_LIBRARY})


###########################################################
################ include path #############################
set(        EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIRS "${EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIR}")
list(APPEND EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIRS "${EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIR}")
list(APPEND EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIRS "${CORE_TYPES_INCLUDE_DIR}")


############################################################################################
# handle the QUIETLY and REQUIRED arguments and set EXM_AAP_EXECUTION_MANAGER_COMMON_STATECLIENT_LIB_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(EXM_PROCESSSTATE_CLIENT_LIB DEFAULT_MSG EXM_PROCESSSTATE_CLIENT_LIB_LIBRARIES EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIR)
# set the EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIR EXM_PROCESSSTATE_CLIENT_LIB_LIBRARY variables as advanced
mark_as_advanced(EXM_PROCESSSTATE_CLIENT_LIB_INCLUDE_DIR EXM_PROCESSSTATE_CLIENT_LIB_LIBRARY)
