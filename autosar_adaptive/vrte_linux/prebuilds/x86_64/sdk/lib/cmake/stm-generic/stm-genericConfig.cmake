# template date 2019/02/28 13:50
#
# Connecting Applications to stm-generic config
#
# Exported variables are:
# STM_GENERIC_FOUND           True when stm-generic was found
# STM_GENERIC_INCLUDE_DIRS    Include directories of stm-generic and its dependencies
# STM_GENERIC_LIBRARY_DIRS    Library directories of stm-generic and its dependencies
# STM_GENERIC_LIBRARIES       All required libraries of stm-generic and its dependencies
# STM_GENERIC_VERSION         stm-generic version
# STM_GENERIC_TOOLS_DIR       Tools directory of stm-generic (e.g. Python scripts)
# STM_GENERIC_CMAKE_DIR       CMake directory of stm-generic (for cmake scripts shared between STM generic and project)
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET STM_GENERIC_EXPORTS OR STM_GENERIC_LINKER_EXPORTS        !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# set version of the offered libs
set(STM_GENERIC_VERSION_MAJOR 9)
set(STM_GENERIC_VERSION_MINOR 0)
set(STM_GENERIC_VERSION_PATCH 0)
# alternatively you can have the version replaced by the template engine automatically
# example:
#  is replaced by a CMake global variable (set e.g. in root CMakeLists file)
# that is called STM_GENERIC_VERSION
# set(STM_GENERIC_VERSION 9.0.0)

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# build the current directory path
get_filename_component(STM_GENERIC_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(STM_GENERIC_INCLUDE_DIR  "${STM_GENERIC_CONFIG_DIR}/../../../include/stm-generic/include" ABSOLUTE)
# build lib directory path
get_filename_component(STM_GENERIC_LIBRARY_DIRS "${STM_GENERIC_CONFIG_DIR}/../../../stm-generic/lib" ABSOLUTE)
# build tools directory path
get_filename_component(STM_GENERIC_TOOLS_DIR "${STM_GENERIC_CONFIG_DIR}/../../../tools" ABSOLUTE)
# build cmake directory path
get_filename_component(STM_GENERIC_CMAKE_DIR "${STM_GENERIC_CONFIG_DIR}/../../../cmake" ABSOLUTE)

# include the targets
include("${CMAKE_CURRENT_LIST_DIR}/stm-genericTarget.cmake")

# find the STM_GENERIC.so library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)
# library sm is the component state library
find_library(STM_GENERIC_LIBRARY NAMES stm-generic PATHS ${STM_GENERIC_LIBRARY_DIRS})
# find further libraries (optional)
# find_library(STM_GENERIC_2_LIBRARY NAMES STM_GENERIC2 PATHS ${STM_GENERIC_LIBRARY_DIRS})
# find_library(STM_GENERIC_3_LIBRARY NAMES STM_GENERIC3 PATHS ${STM_GENERIC_LIBRARY_DIRS})

# build list of all libraries
set(STM_GENERIC_LIBRARIES ${STM_GENERIC_LIBRARY})
# if you have multiple libraries (optional)
# set(STM_GENERIC_LIBRARIES ${STM_GENERIC_LIBRARY} ${STM_GENERIC_2_LIBRARY} ${STM_GENERIC_3_LIBRARY})

# build path of all include directories
set(STM_GENERIC_INCLUDE_DIRS ${STM_GENERIC_INCLUDE_DIR})

# handle the QUIETLY and REQUIRED arguments and set STM_GENERIC_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(STM_GENERIC DEFAULT_MSG
    STM_GENERIC_LIBRARIES)
# set the STM_GENERIC_INCLUDE_DIR STM_GENERIC_LIBRARY variables as advanced
mark_as_advanced(
    STM_GENERIC_INCLUDE_DIR
    STM_GENERIC_LIBRARY)
