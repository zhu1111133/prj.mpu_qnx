# template date 2019/03/08 10:46am
#
# Connecting Applications to safe-json-parser config
#
# Exported variables are:
# SAFE_JSON_PARSER_LIB_FOUND           True when safe-json-parser was found
# SAFE_JSON_PARSER_LIB_INCLUDE_DIRS    Include directories of safe-json-parser and its dependencies
# SAFE_JSON_PARSER_LIB_LIBRARY_DIRS    Library directories of safe-json-parser and its dependencies
# SAFE_JSON_PARSER_LIB_LIBRARIES       All required libraries of safe-json-parser and its dependencies
# SAFE_JSON_PARSER_LIB_VERSION         safe-json-parser version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET SAFE_JSON_PARSER_LIB_EXPORTS OR SAFE_JSON_PARSER_LIB_LINKER_EXPORTS       										  !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                              !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# set version of the offered libs
set(SAFE_JSON_PARSER_LIB_VERSION 0.1.0)

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# build the current directory path
get_filename_component(SAFE_JSON_PARSER_LIB_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(SAFE_JSON_PARSER_LIB_INCLUDE_DIR  "${SAFE_JSON_PARSER_LIB_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(SAFE_JSON_PARSER_LIB_LIBRARY_DIRS "${SAFE_JSON_PARSER_LIB_CONFIG_DIR}/../../" ABSOLUTE)

# find the SAFE_JSON_PARSER_LIB libraries, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)
find_library(SAFE_JSON_PARSER_LIB_LIBRARY NAMES rb-json-parser PATHS ${SAFE_JSON_PARSER_LIB_LIBRARY_DIRS})

#second order dependencies

# build list of all libraries
set(SAFE_JSON_PARSER_LIB_LIBRARIES
    ${SAFE_JSON_PARSER_LIB_LIBRARY}
    )

# build path of all include directories
set(SAFE_JSON_PARSER_LIB_INCLUDE_DIRS
    ${SAFE_JSON_PARSER_LIB_INCLUDE_DIR}
    )

# handle the QUIETLY and REQUIRED arguments and set SAFE_JSON_PARSER_LIB_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(SAFE_JSON_PARSER_LIB DEFAULT_MSG SAFE_JSON_PARSER_LIB_LIBRARIES SAFE_JSON_PARSER_LIB_INCLUDE_DIR)
# set the SAFE_JSON_PARSER_LIB_INCLUDE_DIR SAFE_JSON_PARSER_LIB_LIBRARY variables as advanced
mark_as_advanced(SAFE_JSON_PARSER_LIB_INCLUDE_DIR SAFE_JSON_PARSER_LIB_LIBRARY)
