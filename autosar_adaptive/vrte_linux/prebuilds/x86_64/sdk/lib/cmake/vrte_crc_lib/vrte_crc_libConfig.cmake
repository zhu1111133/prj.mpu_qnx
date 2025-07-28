# template date 2019/02/28 13:50
#
# Connecting Applications to vrte_crc_lib config
#
# Exported variables are:
# VRTE_CRC_LIB_FOUND           True when vrte_crc_lib was found
# VRTE_CRC_LIB_INCLUDE_DIRS    Include directories of vrte_crc_lib and its dependencies
# VRTE_CRC_LIB_LIBRARY_DIRS    Library directories of vrte_crc_lib and its dependencies
# VRTE_CRC_LIB_LIBRARIES       All required libraries of vrte_crc_lib and its dependencies
# VRTE_CRC_LIB_VERSION         vrte_crc_lib version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET VRTE_CRC_LIB_EXPORTS OR VRTE_CRC_LIB_LINKER_EXPORTS        !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
 
# set version of the offered libs
set(VRTE_CRC_LIB_VERSION 19.03)
# alternatively you can have the version replaced by the template engine automatically
# example:
#  is replaced by a CMake global variable (set e.g. in root CMakeLists file)
# that is called VRTE_CRC_LIB_VERSION
# set(VRTE_CRC_LIB_VERSION )
 
# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")
 
# build the current directory path
get_filename_component(VRTE_CRC_LIB_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(VRTE_CRC_LIB_INCLUDE_DIR  "${VRTE_CRC_LIB_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(VRTE_CRC_LIB_LIBRARY_DIRS "${VRTE_CRC_LIB_CONFIG_DIR}/../../" ABSOLUTE)
 
# find the vrte_crc_lib.so library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)
find_library(VRTE_CRC_LIB_LIBRARY NAMES vrte_crc_lib PATHS ${VRTE_CRC_LIB_LIBRARY_DIRS})
 
# build list of all libraries
set(VRTE_CRC_LIB_LIBRARIES ${VRTE_CRC_LIB_LIBRARY})
# if you have multiple libraries (optional)
# set(VRTE_CRC_LIB_LIBRARIES ${VRTE_CRC_LIB_LIBRARY} ${VRTE_CRC_LIB_2_LIBRARY} ${VRTE_CRC_LIB_3_LIBRARY})
 
# build path of all include directories
set(VRTE_CRC_LIB_INCLUDE_DIRS ${VRTE_CRC_LIB_INCLUDE_DIR})
 
# handle the QUIETLY and REQUIRED arguments and set VRTE_CRC_LIB_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(VRTE_CRC_LIB DEFAULT_MSG VRTE_CRC_LIB_LIBRARIES VRTE_CRC_LIB_INCLUDE_DIRS)
# set the VRTE_CRC_LIB_INCLUDE_DIR VRTE_CRC_LIB_LIBRARY variables as advanced
mark_as_advanced(VRTE_CRC_LIB_INCLUDE_DIR VRTE_CRC_LIB_LIBRARY)
