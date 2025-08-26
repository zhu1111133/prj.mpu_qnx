# template date 2019/02/28 13:50
#
# Connecting Applications to idsm config
#
# Exported variables are:
# IDSM_FOUND           True when idsm was found
# IDSM_INCLUDE_DIRS    Include directories of idsm and its dependencies
# IDSM_LIBRARY_DIRS    Library directories of idsm and its dependencies
# IDSM_LIBRARIES       All required libraries of idsm and its dependencies
# IDSM_VERSION         idsm version
# IDSM_DSL_DIR         The DSL exported from idsm package to be used by other FC's.
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET IDSM_EXPORTS OR IDSM_LINKER_EXPORTS        !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# set version of the offered libs
set(idsm_VERSION "@PROJECT_VERSION@")

# build the current directory path
get_filename_component(IDSM_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(IDSM_INCLUDE_DIR  "${IDSM_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(IDSM_LIBRARY_DIRS "${IDSM_CONFIG_DIR}/../../" ABSOLUTE)
# build DSL directory path
get_filename_component(IDSM_DSL_DIR  "${IDSM_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE)

# dsl file path
set(idsm_DSLS "${IDSM_DSL_DIR}/IDSM.ecucfgdsl")
set(IDSM_DSLS "${idsm_DSLS}")

# find the IDSM library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)


###########################################################
########### Add Secondary level dependencies ##############
find_package(core-types REQUIRED)
find_package(log-framework-if REQUIRED)

###########################################################
################ build list of all libraries ##############

find_library( IDSM_LIBRARY NAMES idsm PATHS ${IDSM_LIBRARY_DIRS})
list(  APPEND IDSM_LIBRARY "${CORE_TYPES_LIBRARIES}")
list(  APPEND IDSM_LIBRARY "${LOG_FRAMEWORK_IF_LIBRARIES}")

set(IDSM_LIBRARIES
    ${IDSM_LIBRARY})

###########################################################
################ include path #############################
set(        IDSM_INCLUDE_DIRS "${IDSM_INCLUDE_DIR}")
list(APPEND IDSM_INCLUDE_DIRS "${IDSM_INCLUDE_DIR}/ara/idsm")
list(APPEND IDSM_INCLUDE_DIRS "${CORE_TYPES_INCLUDE_DIRS}")

############################################################################################
# handle the QUIETLY and REQUIRED arguments and set IDSM_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(IDSM DEFAULT_MSG IDSM_LIBRARIES IDSM_INCLUDE_DIR)
# set the IDSM_INCLUDE_DIR IDSM_LIBRARY variables as advanced
mark_as_advanced(IDSM_INCLUDE_DIR IDSM_LIBRARY)
