# template date 2019/02/28 13:50
#
# Connecting Applications to DLT library cmake config
#
# Exported variables are:
# LOG_DLT_LIB_FOUND           	True when LOG_DLT_LIB was found
# LOG_DLT_LIB_INCLUDE_DIRS    	Include directories of LOG_DLT_LIB and its dependencies
# LOG_DLT_LIB_LIBRARY_DIRS    	Library directories of LOG_DLT_LIB and its dependencies
# LOG_DLT_LIB_LIBRARIES       	All required libraries of LOG_DLT_LIB and its dependencies
# LOG_DLT_LIB_VERSION         	LOG_DLT_LIB version
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET LOG_DLT_LIB_EXPORTS OR LOG_DLT_LIB_LINKER_EXPORTS        							      !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
 
# set version of the offered libs
set(log-dlt-lib_VERSION 2.18.8)

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")
 
# build the current directory path
get_filename_component(log-dlt-lib_CONFIG_DIR   "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(log-dlt-lib_INCLUDE_DIR  "${log-dlt-lib_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(log-dlt-lib_LIBRARY_DIRS "${log-dlt-lib_CONFIG_DIR}/../../" ABSOLUTE)
 
# find the librb-dlt.so library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)
find_library(log-dlt-lib_LIBRARY NAMES rb-dlt PATHS ${log-dlt-lib_LIBRARY_DIRS})
 
# build list of all libraries
set(log-dlt-lib_LIBRARIES ${log-dlt-lib_LIBRARY})
 
# build path of all include directories
set(log-dlt-lib_INCLUDE_DIRS ${log-dlt-lib_INCLUDE_DIR})
 
# handle the QUIETLY and REQUIRED arguments and set log-dlt-lib_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(log-dlt-lib DEFAULT_MSG log-dlt-lib_LIBRARIES log-dlt-lib_INCLUDE_DIR)

# support of old style export variables
set(LOG_DLT_LIB_FOUND ${log-dlt-lib_FOUND})
set(LOG_DLT_LIB_CONFIG_DIR ${log-dlt-lib_CONFIG_DIR})
set(LOG_DLT_LIB_INCLUDE_DIR ${log-dlt-lib_INCLUDE_DIR})
set(LOG_DLT_LIB_INCLUDE_DIRS ${log-dlt-lib_INCLUDE_DIRS})
set(LOG_DLT_LIB_LIBRARY_DIRS ${log-dlt-lib_LIBRARY_DIRS})
set(LOG_DLT_LIB_LIBRARIES ${log-dlt-lib_LIBRARIES})
set(LOG_DLT_LIB_VERSION ${log-dlt-lib_VERSION})

# set the LOG_DLT_LIB_INCLUDE_DIR LOG_DLT_LIB_LIBRARY variables as advanced
mark_as_advanced(LOG_DLT_LIB_INCLUDE_DIR LOG_DLT_LIB_LIBRARY)

