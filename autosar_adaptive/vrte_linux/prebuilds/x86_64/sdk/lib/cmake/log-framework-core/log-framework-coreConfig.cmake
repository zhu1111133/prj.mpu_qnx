# template date 2021/09/27 19:50
#
# Connecting Applications to log-framework-core CMake config
#
# Exported variables are:
# LOG_FRAMEWORK_CORE_FOUND                    True, since ara-log config was found
# LOG_FRAMEWORK_CORE_INCLUDE_DIRS             Include directories of ara-log and its dependencies
# LOG_FRAMEWORK_CORE_LIBRARY_DIRS             Library directories of ara-log and its dependencies
# LOG_FRAMEWORK_CORE_LIBRARIES                All required libraries of ara-log and its dependencies
#
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !
# !                                                                                               !
# ! DO NOT SET LOG_FRAMEWORK_CORE_EXPORTS OR LOG_FRAMEWORK_CORE_LINKER_EXPORTS                          !
# ! BECAUSE THEY MAY BE PASSED TO THE WHOLE PROJECT                                               !
# !                                                                                               !
# ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION ! ATTENTION !

# set version of the offered libs
set(log-framework-core_VERSION ar-21-11)

find_package(core-types REQUIRED)
find_package(exm-executionclient-lib REQUIRED)

# libraries need to come with absolute directories
# (see link_directories-docu: https://cmake.org/cmake/help/v3.9/command/link_directories.html?highlight=link_directories:
#  "[..]Note that this command is rarely necessary. Library locations returned by find_package() and find_library() are absolute paths[..]")

# build the current directory path
get_filename_component(log-framework-core_CONFIG_DIR           "${CMAKE_CURRENT_LIST_FILE}" PATH)
# build include directory path
get_filename_component(log-framework-core_INCLUDE_DIR          "${log-framework-core_CONFIG_DIR}/../../../include" ABSOLUTE)
# build lib directory path
get_filename_component(log-framework-core_LIBRARY_DIRS         "${log-framework-core_CONFIG_DIR}/../../" ABSOLUTE)

# find the libara-logging.so library, usage of find_library to ensure the library is really existing in the file system
# (get_filename_component only generates a path without testing for existance)
# the name of the library has to be given without lib and file extension (e.g. libara_exec.so is becoming ara_exec)

find_library(log-framework-core_LIBRARY NAMES rb-aralog-core PATHS ${log-framework-core_LIBRARY_DIRS})

# build list of all libraries
set(log-framework-core_LIBRARIES
    ${core-types_LIBRARIES}
    ${EXM_EXECUTIONCLIENT_LIB_LIBRARIES}
    ${log-framework-core_LIBRARY}
    )

find_package(flatcfg-lib REQUIRED)
list(APPEND log-framework-core_LIBRARIES ${flatcfg-lib_LIBRARIES})

# build path of all include directories
set(log-framework-core_INCLUDE_DIRS
    #    ${log-framework-core_INCLUDE_DIR}
    ${core-types_INCLUDE_DIRS}
    )

# handle the QUIETLY and REQUIRED arguments and set log-framework-core_FOUND to TRUE
# if all listed variables are TRUE
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(log-framework-core DEFAULT_MSG log-framework-core_LIBRARIES log-framework-core_INCLUDE_DIR)

# support of old style exported variables
set(LOG_FRAMEWORK_CORE_FOUND  ${log-framework-core_FOUND})
set(LOG_FRAMEWORK_CORE_CONFIG_DIR   ${log-framework-core_CONFIG_DIR})
set(LOG_FRAMEWORK_CORE_INCLUDE_DIR ${log-framework-core_INCLUDE_DIR})
set(LOG_FRAMEWORK_CORE_INCLUDE_DIRS ${log-framework-core_INCLUDE_DIRS})
set(LOG_FRAMEWORK_CORE_LIBRARY_DIRS ${log-framework-core_LIBRARY_DIRS})
set(LOG_FRAMEWORK_CORE_LIBRARIES ${log-framework-core_LIBRARIES})
set(LOG_FRAMEWORK_CORE_VERSION ${log-framework-core_VERSION})

# set the LOG_FRAMEWORK_CORE_INCLUDE_DIR LOG_FRAMEWORK_CORE_LIBRARY variables as advanced
mark_as_advanced(LOG_FRAMEWORK_CORE_INCLUDE_DIR LOG_FRAMEWORK_CORE_LIBRARY)
