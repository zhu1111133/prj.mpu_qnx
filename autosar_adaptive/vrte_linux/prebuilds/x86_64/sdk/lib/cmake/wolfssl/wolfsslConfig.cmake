# template date 2021/10/20 13:50
#
# Connecting Applications to wolfssl CMake config
#
# Exported variables are:
# wolfssl_FOUND           True when sec-vrte-wolfsslscripts was found
# wolfssl_INCLUDE_DIRS    Include directories of sec-vrte-wolfsslscripts and its dependencies
# wolfssl_LIBRARY_DIRS    Library directories of sec-vrte-wolfsslscripts and its dependencies
# wolfssl_LIBRARIES       All required libraries of sec-vrte-wolfsslscripts and its dependencies
# wolfssl_VERSION         sec-vrte-wolfsslscripts version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET wolfssl_EXPORTS OR wolfssl_LINKER_EXPORTS        !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
 
# set version of the offered libs
set(wolfssl_VERSION 1.0)
# alternatively you can have the version replaced by the template engine automatically
# example:
# @wolfssl_VERSION@ is replaced by a CMake global variable (set e.g. in root CMakeLists file)
# that is called wolfssl_VERSION
# set(wolfssl_VERSION @wolfssl_VERSION@)
 
# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")
 
# build the current directory path
get_filename_component(wolfssl_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(wolfssl_INCLUDE_DIR  "${wolfssl_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(wolfssl_LIBRARY_DIRS "${wolfssl_CONFIG_DIR}/../../" ABSOLUTE)
 
# find the cvc.a library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)
find_library(wolfssl_LIBRARY NAMES wolfssl PATHS ${wolfssl_LIBRARY_DIRS})
# find further libraries (optional)
# find_library(wolfssl_2_LIBRARY NAMES wolfssl2 PATHS ${wolfssl_LIBRARY_DIRS})
# find_library(wolfssl_3_LIBRARY NAMES wolfssl3 PATHS ${wolfssl_LIBRARY_DIRS})
 
# build list of all libraries
set(wolfssl_LIBRARIES ${wolfssl_LIBRARY})
# if you have multiple libraries (optional)
# set(wolfssl_LIBRARIES ${wolfssl_LIBRARY} ${wolfssl_2_LIBRARY} ${wolfssl_3_LIBRARY})
 
# build path of all include directories
set(wolfssl_INCLUDE_DIRS ${wolfssl_INCLUDE_DIR})
 
# handle the QUIETLY and REQUIRED arguments and set wolfssl_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(wolfssl DEFAULT_MSG wolfssl_LIBRARIES wolfssl_INCLUDE_DIR)
# set the wolfssl_INCLUDE_DIR wolfssl_LIBRARY variables as advanced
mark_as_advanced(wolfssl_INCLUDE_DIR wolfssl_LIBRARY)