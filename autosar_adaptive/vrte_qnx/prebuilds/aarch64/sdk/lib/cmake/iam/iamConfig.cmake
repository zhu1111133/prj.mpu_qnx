# Exported variables are:
# IAM_FOUND           True when iam was found
# IAM_INCLUDE_DIRS    Include directories of iam and its dependencies
# IAM_VERSION         iam version
# IAM_DSL_DIR         The DSL exported from iam package to be used by other FC's.
# IAM_LIBRARY_DIRS    Library directories of iam 
# IAM_LIBRARIES      All required libraries of iam and its dependencies
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET IAM_EXPORTS OR IAM_LINKER_EXPORTS        !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# set version of the offered libs
set(sec_aap_iam_VERSION "@PROJECT_VERSION@")

# build the current directory path
get_filename_component(IAM_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(IAM_INCLUDE_DIR  "${IAM_CONFIG_DIR}/../../../include" ABSOLUTE)
# build DSL directory path
get_filename_component(IAM_DSL_DIR  "${IAM_CONFIG_DIR}/../../../studioartifacts/dsls" ABSOLUTE)
# build lib directory path
get_filename_component(IAM_LIBRARY_DIRS "${IAM_CONFIG_DIR}/../../" ABSOLUTE)

# dsl file path
set(IAM_DSLS "${IAM_DSL_DIR}/IAM.ecucfgdsl")

###########################################################
################ build list of all libraries ##############
find_library(IAM_LIBRARY NAMES iam PATHS ${IAM_LIBRARY_DIRS} REQUIRED)

set(IAM_LIBRARIES
    ${IAM_LIBRARY})
###########################################################
################ include path #############################
set(IAM_INCLUDE_DIRS "${IAM_INCLUDE_DIR}")
list(APPEND IAM_INCLUDE_DIRS "${IAM_INCLUDE_DIR}/ara/iam")
