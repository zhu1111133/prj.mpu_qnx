# template date 2019/02/28 13:50
#
# Connecting Applications to exm-aap-execution-manager config
#
# Exported variables are:
# EXM_EXECUTIONCLIENT_LIB_FOUND           True when exm-aap-execution-manager was found
# EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS    Include directories of exm-aap-execution-manager and its dependencies
# EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS    Library directories of exm-aap-execution-manager and its dependencies
# EXM_EXECUTIONCLIENT_LIB_LIBRARIES       All required libraries of exm-aap-execution-manager and its dependencies
# EXM_EXECUTIONCLIENT_LIB_VERSION         exm-aap-execution-manager version
# EXM_EXECUTIONCLIENT_LIB_DSLS_DIR        Directory of the dsl file
# EXM_EXECUTIONCLIENT_LIB_EXM_DSLS        Path to the dsl file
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
get_filename_component(EXM_EXECUTIONCLIENT_LIB_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR  "${EXM_EXECUTIONCLIENT_LIB_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS "${EXM_EXECUTIONCLIENT_LIB_CONFIG_DIR}/../../" ABSOLUTE)
# build dsl directory path
get_filename_component(EXM_EXECUTIONCLIENT_LIB_DSLS_DIR "${EXM_EXECUTIONCLIENT_LIB_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE) 
# build dsl file path
get_filename_component(EXM_EXECUTIONCLIENT_LIB_EXM_DSLS "${EXM_EXECUTIONCLIENT_LIB_DSLS_DIR}/EXM.ecucfgdsl" ABSOLUTE) 

# find the EXM_EXECUTIONCLIENT_LIB library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)

###########################################################
########### Add Secondary level dependencies ##############
find_package(core-types REQUIRED)
find_package(safe-json-parser-lib REQUIRED)


###########################################################
################ build list of all libraries ##############

find_library( EXM_EXECUTIONCLIENT_LIB_LIBRARY_ARA_EXEC NAMES rb-ara-exec PATHS ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS})
find_library( EXM_THREAD_CLIENT_LIB_LIBRARY NAMES rb-thclt PATHS ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_DIRS})
list(  APPEND EXM_EXECUTIONCLIENT_LIB_LIBRARY_ARA_EXEC "${CORE_TYPES_LIBRARIES}")
list(  APPEND EXM_EXECUTIONCLIENT_LIB_LIBRARY_ARA_EXEC "${SAFE_JSON_PARSER_LIB_LIBRARY}")

set(EXM_EXECUTIONCLIENT_LIB_LIBRARIES
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARY_ARA_EXEC}
    ${EXM_THREAD_CLIENT_LIB_LIBRARY})

###########################################################
################ include path #############################
set(        EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS "${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR}")
list(APPEND EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS "${EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR}/ara/exec")
list(APPEND EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIRS "${CORE_TYPES_INCLUDE_DIRS}")

###########################################################
################ dsl path #############################
set(        EXM_EXECUTIONCLIENT_LIB_DSLS_DIR "${EXM_EXECUTIONCLIENT_LIB_DSLS_DIR}")
set(        EXM_EXECUTIONCLIENT_LIB_EXM_DSLS "${EXM_EXECUTIONCLIENT_LIB_EXM_DSLS}")


############################################################################################
# handle the QUIETLY and REQUIRED arguments and set EXM_EXECUTIONCLIENT_LIB_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(EXM_EXECUTIONCLIENT_LIB DEFAULT_MSG EXM_EXECUTIONCLIENT_LIB_LIBRARIES EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR EXM_EXECUTIONCLIENT_LIB_DSLS_DIR EXM_EXECUTIONCLIENT_LIB_EXM_DSLS)
# set the EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR EXM_EXECUTIONCLIENT_LIB_LIBRARY variables as advanced
mark_as_advanced(EXM_EXECUTIONCLIENT_LIB_INCLUDE_DIR EXM_EXECUTIONCLIENT_LIB_LIBRARY EXM_EXECUTIONCLIENT_LIB_DSLS_DIR EXM_EXECUTIONCLIENT_LIB_EXM_DSLS)
