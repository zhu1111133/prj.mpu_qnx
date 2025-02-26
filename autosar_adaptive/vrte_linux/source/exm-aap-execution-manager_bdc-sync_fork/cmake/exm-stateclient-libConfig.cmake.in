# template date 2019/02/28 13:50
#
# Connecting Applications to exm-aap-execution-manager config
#
# Exported variables are:
# EXM_STATECLIENT_LIB_FOUND           True when exm-aap-execution-manager was found
# EXM_STATECLIENT_LIB_INCLUDE_DIRS    Include directories of exm-aap-execution-manager and its dependencies
# EXM_STATECLIENT_LIB_LIBRARY_DIRS    Library directories of exm-aap-execution-manager and its dependencies
# EXM_STATECLIENT_LIB_LIBRARIES       All required libraries of exm-aap-execution-manager and its dependencies
# EXM_STATECLIENT_LIB_VERSION         exm-aap-execution-manager version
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
get_filename_component(EXM_STATECLIENT_LIB_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(EXM_STATECLIENT_LIB_INCLUDE_DIR  "${EXM_STATECLIENT_LIB_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(EXM_STATECLIENT_LIB_LIBRARY_DIRS "${EXM_STATECLIENT_LIB_CONFIG_DIR}/../../" ABSOLUTE)

# find the EXM_STATECLIENT_LIB library, usage of find_library to ensure the library is really existing in the file system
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

find_package(safe-json-parser-lib)
if(SAFE_JSON_PARSER_LIB_FOUND)
    message(STATUS "safe-json-parser-lib was found")
else()
    message(FATAL_ERROR "safe-json-parser was not found, please check your dependency config file!")
endif()


###########################################################
################ build list of all libraries ##############

find_library(EXM_STATECLIENT_LIB_LIBRARY_STATE_CLIENT NAMES rb-state-client PATHS ${EXM_STATECLIENT_LIB_LIBRARY_DIRS})
# nothing to append

find_library( EXM_STATECLIENT_LIB_LIBRARY_ARA_EXEC_STATE_CLIENT NAMES rb-ara-exec-state-client PATHS ${EXM_STATECLIENT_LIB_LIBRARY_DIRS})
list(  APPEND EXM_STATECLIENT_LIB_LIBRARY_ARA_EXEC_STATE_CLIENT "${core-types_LIBRARIES}")
list(  APPEND EXM_STATECLIENT_LIB_LIBRARY_ARA_EXEC_STATE_CLIENT "${ECUCFG_LIB_LIBRARIES}")
list(  APPEND EXM_STATECLIENT_LIB_LIBRARY_ARA_EXEC_STATE_CLIENT "${EXM_AAP_EXECUTION_MANAGER_LIBRARY_STATE_CLIENT}")

set(EXM_STATECLIENT_LIB_LIBRARIES
    ${EXM_STATECLIENT_LIB_LIBRARY_STATE_CLIENT}
    ${EXM_STATECLIENT_LIB_LIBRARY_ARA_EXEC_STATE_CLIENT})


###########################################################
################ include path #############################
set(        EXM_STATECLIENT_LIB_INCLUDE_DIRS "${EXM_STATECLIENT_LIB_INCLUDE_DIR}")
list(APPEND EXM_STATECLIENT_LIB_INCLUDE_DIRS "${EXM_STATECLIENT_LIB_INCLUDE_DIR}/ara/exec")
list(APPEND EXM_COMMON_STATECLIENT_LIB_INCLUDE_DIRS "${EXM_STATECLIENT_LIB_INCLUDE_DIR}/exm")
list(APPEND EXM_STATECLIENT_LIB_INCLUDE_DIRS "${EXM_STATECLIENT_LIB_INCLUDE_DIR}/ldr")
list(APPEND EXM_STATECLIENT_LIB_INCLUDE_DIRS "${EXM_STATECLIENT_LIB_INCLUDE_DIR}/rep")
list(APPEND EXM_STATECLIENT_LIB_INCLUDE_DIRS "${EXM_STATECLIENT_LIB_INCLUDE_DIR}/utils")
list(APPEND EXM_STATECLIENT_LIB_INCLUDE_DIRS "${CORE_TYPES_INCLUDE_DIR}")


############################################################################################
# handle the QUIETLY and REQUIRED arguments and set EXM_AAP_EXECUTION_MANAGER_COMMON_STATECLIENT_LIB_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(EXM_STATECLIENT_LIB DEFAULT_MSG EXM_STATECLIENT_LIB_LIBRARIES EXM_STATECLIENT_LIB_INCLUDE_DIR)
# set the EXM_STATECLIENT_LIB_INCLUDE_DIR EXM_STATECLIENT_LIB_LIBRARY variables as advanced
mark_as_advanced(EXM_STATECLIENT_LIB_INCLUDE_DIR EXM_STATECLIENT_LIB_LIBRARY)
